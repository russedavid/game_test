import * as THREE from 'three';
import {GLTFLoader} from 'three/addons/loaders/GLTFLoader.js';
import {mergeGeometries} from 'three/addons/utils/BufferGeometryUtils.js';

// A normal local script element works with file:// in browsers that reject
// file-to-file fetch. Never replace a failed model with a screenshot.
const pending = new Map(), cache = new Map();
window.eisenbergChunk = (key, payload) => {
  const pendingChunk = pending.get(key);
  if (!pendingChunk) return;
  try {
    const string = atob(payload), bytes = new Uint8Array(string.length);
    for (let i = 0; i < bytes.length; ++i) bytes[i] = string.charCodeAt(i);
    pendingChunk.resolve(bytes);
  } catch (e) { pendingChunk.reject(e); }
  pending.delete(key);
};
function chunk(key) {
  if (cache.has(key)) return cache.get(key);
  const promise = new Promise((resolve, reject) => {
    const s = document.createElement('script');
    const fail = () => {
      s.remove();
      if (!pending.has(key)) return;
      pending.delete(key);
      reject(new Error('Missing or unreadable data/' + key + '.js'));
    };
    pending.set(key,{resolve,reject});
    s.async = true;
    s.onload = fail;
    s.onerror = fail;
    s.src = 'data/' + key + '.js';
    document.head.appendChild(s);
  });
  cache.set(key,promise);
  promise.then(() => { if (!key.startsWith('tex_')) cache.delete(key); }, () => cache.delete(key));
  return promise;
}
async function exactModel(id) {
  const index = window.eisenbergIndex;
  if (!index) throw new Error('Missing data/index.js. Run python3 tools/december/pack.py.');
  if (index.error) throw new Error(index.error);
  const meta = index.models[id];
  if (!meta) throw new Error('Missing model entry for '+id);
  if (meta.error) throw new Error(meta.error);
  const [core, ...textures] = await Promise.all([chunk(id),...meta.textures.map(([key]) => chunk(key))]);
  if (!window.DecompressionStream) throw new Error('This viewer needs browser support for local gzip decompression.');
  const source = new Blob([core]).stream().pipeThrough(new DecompressionStream('gzip'));
  const bytes = new Uint8Array(await new Response(source).arrayBuffer());
  if (bytes.length !== meta.bytes) throw new Error(id+'.glb size mismatch');
  meta.textures.forEach(([key,offset,length],i) => {
    if (textures[i].length !== length) throw new Error('Incomplete picture '+key);
    bytes.set(textures[i],offset);
  });
  if (!crypto.subtle) throw new Error('File verification requires a local file, localhost or HTTPS.');
  const sum = new Uint8Array(await crypto.subtle.digest('SHA-256',bytes));
  if (Array.from(sum,x=>x.toString(16).padStart(2,'0')).join('') !== meta.sha)
    throw new Error('The offline copy of '+id+'.glb differs from its recorded export. Repack the study.');
  return bytes.buffer;
}
// Batch rigid surfaces only. Keep every animated pivot, cylinder, accessory
// and skinned or morphable mesh independent. This changes no source data.
const liveRoot = /^(?:Branch_\d+|Jaw_\d+|Pressure_\d+|Eye_\d+|Caudal_whip|Crust_\d+|Feeding_fan|Cylinder_\d+|Lid|Mailbag|RearDoor_[LR]|Carpet|Bathroom_hinge|Recorder_drum|Recorder_pen|District_bag)$/;
function batch(root) {
  root.updateMatrixWorld(true);
  const buckets=new Map();
  root.traverse(o=>{
    if (!o.isMesh) return;
    o.castShadow=!o.material.transparent;
    o.receiveShadow=true;
    // The little bound parts of an animated face can travel well beyond
    // their individual rest-pose bounding spheres during the seat motion.
    if (o.isSkinnedMesh) o.frustumCulled=false;
    if (o.material.map) o.material.map.anisotropy = 4;
    if (o.material.transparent) {
      o.material.depthWrite=false;
      o.material.forceSinglePass=true;
      o.renderOrder=/Dorsum/.test(o.name)?3:/Ventral/.test(o.name)?0:1;
    }
    if (o.children.length || liveRoot.test(o.name) || o.isSkinnedMesh || o.morphTargetInfluences?.length ||
        Array.isArray(o.material) || !o.geometry.index) return;
    let a=o.parent;
    while(a!==root && !liveRoot.test(a.name)) a=a.parent;
    const attrs=Object.entries(o.geometry.attributes)
      .map(([k,v])=>[k,v.itemSize,v.array.constructor.name,v.normalized].join('-')).sort().join('/');
    const key=[a.id,o.material.id,o.renderOrder,attrs].join(' ');
    if(!buckets.has(key)) buckets.set(key,{a,meshes:[]});
    buckets.get(key).meshes.push(o);
  });
  for (const {a,meshes} of buckets.values()) {
    if (meshes.length<3) continue;
    const inverse=a.matrixWorld.clone().invert();
    const list=meshes.map(o => o.geometry.clone().applyMatrix4(new THREE.Matrix4().multiplyMatrices(inverse,o.matrixWorld)));
    const merged=mergeGeometries(list,false);
    if(!merged) throw new Error('Unable to combine '+meshes[0].material.name+' in '+a.name);
    const first=meshes[0], m=new THREE.Mesh(merged, first.material);
    m.name=first.material.name+' batch';
    m.receiveShadow=first.receiveShadow; m.castShadow=first.castShadow; m.renderOrder=first.renderOrder;
    a.add(m);
    for (let i=0;i<meshes.length;i++) {meshes[i].removeFromParent(); list[i].dispose();}
  }
}

export async function model(id) {
  try {
    const b=await exactModel(id);
    const {scene:root,animations}=await new GLTFLoader().parseAsync(b,'');
    batch(root);
    if (animations.length>1) throw new Error('Select a single scene take before export');
    const mixer=animations.length ? new THREE.AnimationMixer(root) : null;
    const clip=animations[0];
    const start=clip?Math.min(...clip.tracks.map(t=>t.times[0])):0;
    const duration=clip?clip.duration-start:0;
    if (mixer) mixer.clipAction(clip).play();
    const map=new Map();
    root.traverse(o=>{if(liveRoot.test(o.name))map.set(o.name,o);});
    return {
      root, id, start, duration, clip,
      part(name) {
        const part=map.get(name);
        if(!part) throw new Error(id+'.glb is missing '+name);
        return part;
      },
      apply(p) {
        if (mixer) {
          if(p==null || p<0) {
            mixer.stopAllAction();
          } else {
            const action=mixer.clipAction(clip);
            if(!action.isRunning()) action.reset().play();
            mixer.setTime(start+Math.min(.9999999,p)*duration);
          }
        }
      },
      dispose(){
        if (mixer){mixer.stopAllAction();mixer.uncacheRoot(root);}
        dispose(root);
      }
    };
  } catch (e) {throw new Error(id+'.glb — '+(e.message||String(e)));}
}

export function dispose(root){
  root.removeFromParent();
  const textures=new Set(), mats=new Set(), geometries=new Set(), rigs=new Set();
  root.traverse(o=>{
    if(o.geometry) geometries.add(o.geometry);
    if(o.skeleton) rigs.add(o.skeleton);
    if(o.material) for(const m of [o.material].flat())mats.add(m);
  });
  for(const m of mats) {
    for(const prop of Object.values(m)) if(prop?.isTexture) textures.add(prop);
    m.dispose();
  }
  // Several materials can share one ImageBitmap. Dispose the GL resources
  // here and let the browser retire each bitmap after its last upload.
  for(const t of textures)t.dispose();
  for(const g of geometries)g.dispose();
  for(const s of rigs)s.dispose();
}
