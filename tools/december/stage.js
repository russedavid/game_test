import * as THREE from 'three';
import {OrbitControls} from 'three/addons/controls/OrbitControls.js';
import {RoomEnvironment} from 'three/addons/environments/RoomEnvironment.js';
import {dispose} from './loader.js';

const V=THREE.Vector3;
export function makeStage(el,redraw,failure) {
  const renderer=new THREE.WebGLRenderer({canvas:el,alpha:true,antialias:true,powerPreference:'high-performance'});
  renderer.setClearColor(0x111e23,0);
  renderer.shadowMap.enabled=true;
  renderer.shadowMap.type=THREE.PCFSoftShadowMap;
  renderer.shadowMap.autoUpdate=false;
  renderer.toneMapping=THREE.ACESFilmicToneMapping;
  renderer.toneMappingExposure=1.02;
  renderer.debug.onShaderError=(gl,program,vs,fs)=>failure(new Error([gl.getProgramInfoLog(program),gl.getShaderInfoLog(vs),gl.getShaderInfoLog(fs)].filter(Boolean).join(' / ')||'Shader compilation failed'));
  el.addEventListener('webglcontextlost',e=>{e.preventDefault();failure(new Error('The graphics context was lost. Reload the page to rebuild the scene.'));});
  const room=new RoomEnvironment(), pmrem=new THREE.PMREMGenerator(renderer);
  const ambient=pmrem.fromScene(room,.031).texture;
  room.dispose();pmrem.dispose();
  const scene=new THREE.Scene();
  scene.environment=ambient;
  scene.environmentIntensity=.258;
  const camera=new THREE.OrthographicCamera(-1,1,1,-1,.02,82);
  const controls=new OrbitControls(camera,el);
  controls.target.set(0,.7,0);controls.enableDamping=false;
  controls.zoomToCursor=true;controls.minZoom=.39;controls.maxZoom=17;
  controls.screenSpacePanning=true;controls.rotateSpeed=.698;controls.zoomSpeed=1.162;
  controls.minPolarAngle=.013;controls.maxPolarAngle=Math.PI-.013;
  controls.addEventListener('change',redraw);
  const floor=new THREE.Group(),lights=new THREE.Group();
  scene.add(floor,lights);
  let width=0,height=0,view=null,ratio=1;
  function resize() {
    const w=el.clientWidth,h=el.clientHeight;
    if(!w||!h)return;
    if(w!==width || h!==height) {
      width=w;height=h;ratio=w/h;
      renderer.setPixelRatio(Math.min(window.devicePixelRatio||1,1.9,2500/w));
      renderer.setSize(w,h,false);
    }
    if(view) {
      const v=Math.max(view.h,view.w/ratio)*(view.label==='Room'?1.091:1.024);
      camera.left=-v*ratio/2;camera.right=v*ratio/2;
      camera.top=v/2;camera.bottom=-v/2;
      camera.updateProjectionMatrix();
    }
    redraw();
  }
  const obs=new ResizeObserver(resize);
  obs.observe(el);
  function frame(v){
    view=v;
    resize();
    const pitch=v.pitch, yaw=v.yaw;
    controls.target.fromArray(v.at);
    const dir=new V(Math.sin(yaw)*Math.cos(pitch),Math.sin(pitch),Math.cos(yaw)*Math.cos(pitch));
    camera.position.copy(controls.target).addScaledVector(dir,24);
    camera.zoom=1;
    camera.near=.1;camera.far=52;
    camera.updateProjectionMatrix();
    controls.update();redraw();
  }
  function zoom(f) {
    camera.zoom=THREE.MathUtils.clamp(camera.zoom*f,controls.minZoom,controls.maxZoom);
    camera.updateProjectionMatrix();controls.update();redraw();
  }
  function resetLights() {
    for(const l of lights.children)l.shadow?.dispose();
    lights.clear();
    if (floor.children.length) {dispose(floor);floor.clear();scene.add(floor);}
  }
  function light(study) {
    resetLights();
    const id=study.id;
    const room=!!study.extras, person=study.group==='People';
    const size=room?12.68:person?2.6:id==='relais'?12.8:id==='stimmen'?1.313:id==='aderbaum'?1.945:id==='postwagen'?6.34:5.27;
    const target=new V(...study.views[0].at);
    scene.environmentIntensity=room?.127:person?.201:.241;
    renderer.toneMappingExposure=room?.975:id==='schneemaul'?.891:1.018;
    lights.add(new THREE.HemisphereLight(0xc4e2ff,0x92715b,room?.854:person?1.146:1.093));
    const key=new THREE.DirectionalLight(room?0xffddaa:0xffecd5,room?1.445:person?2.09:1.87);
    key.position.set(.522,1.58,-.639);
    if(!room)key.position.set(-.968,1.359,.891);
    key.position.multiplyScalar(size).add(target);
    key.target.position.copy(target);
    key.castShadow=true;
    key.shadow.mapSize.set(2048,2048);
    const extent=size*.538;
    Object.assign(key.shadow.camera,{left:-extent,right:extent,top:extent,bottom:-extent,near:.064,far:size*4.281});
    key.shadow.camera.updateProjectionMatrix();
    key.shadow.normalBias=size*.000806;
    key.shadow.bias=-.000131;
    key.shadow.radius=2;
    lights.add(key,key.target);
    const fill=new THREE.DirectionalLight(0xadcfe1,room?.717:.752);
    fill.position.set(room?-.737:1.34,.616,.857).multiplyScalar(12);lights.add(fill);
    const rim=new THREE.DirectionalLight(0xc1e2ff,room?.741:1.626);
    rim.position.set(.481,1.565,-1.548).multiplyScalar(12);
    lights.add(rim);
    const bulb=(x,y,z,color,intensity,distance)=>{
      const l=new THREE.PointLight(color,intensity,distance,2);
      l.position.set(x,y,z);lights.add(l);
    };
    if(id==='vermittlung'){
      for(const x of [-1.14,.21,1.503])bulb(x,1.961,-1.136,0xffcc84,1.888,2.92);
      bulb(3.1,2.087,.29,0xbfe5ff,3.42,4.33);
      bulb(-2.57,1.89,1.04,0xffcd85,2.194,3.556);
      bulb(-2.937,2.421,-1.956,0xffe0a3,1.931,3.061);
    }else if(id==='wohnung12'){
      bulb(-.576,1.368,-2.593,0xffb975,2.97,3.913);
      bulb(-3.674,1.583,-.581,0xffcb87,2.16,2.567);
      bulb(.2,2.05,2.77,0xffc682,2.954,4.01);
      bulb(3.686,2.14,.971,0xffe391,1.731,2.742);
      bulb(3.171,1.792,-2.445,0xff1812,6.31,2.551);
      bulb(2.441,2.233,-1.319,0xea3920,3.292,3.741);
    }else if(id==='sortierraum'){
      bulb(2.017,2.337,-1.016,0xffce99,3.81,4.125);
      bulb(-1.751,2.298,-2.43,0xfde2a2,2.48,3.525);
      bulb(1.624,2.332,-2.719,0xb8e2ff,2.52,4.881);
      bulb(-2.912,2.263,.537,0xffc27b,3.281,5.935);
    }else if(id==='relais')bulb(-.167,2.251,2.436,0xffbd6d,1.93,3.496);
    else if(id==='aderbaum')bulb(-.38,.91,.86,0xffca83,.535,1.476);
    const floorY=room?-.33:id==='relais'?-.106:id==='aderbaum'?-.08:id==='schneemaul'?-.023:id==='untermieter'?-.035:-.009;
    const plane=new THREE.Mesh(new THREE.PlaneGeometry(size*4,size*4),new THREE.ShadowMaterial({opacity:room?.22:.277,depthWrite:false,color:0x020b0e}));
    plane.rotation.x=-Math.PI/2;
    plane.position.y=floorY;plane.receiveShadow=true;floor.add(plane);
    const contact=(w,d,y,x=0,z=0)=>{
      const geo=new THREE.PlaneGeometry(w,d);
      const shade=new THREE.ShaderMaterial({transparent:true,depthWrite:false,
        vertexShader:'varying vec2 cuv; void main(){cuv=uv; gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.0);}',
        fragmentShader:'varying vec2 cuv; void main(){float r=length(cuv-.5)*2.; float a=pow(max(0.,1.-r*r),3.5); gl_FragColor=vec4(.012,.039,.052,.49*a);}'});
      const mesh=new THREE.Mesh(geo,shade);
      mesh.position.set(x,y,z);mesh.rotation.x=-Math.PI/2;floor.add(mesh);
    };
    if(person)contact(1.245,.816,floorY+.004);
    else if(room)contact(size*1.623,size*1.344,floorY-.08);
    else if(id==='postwagen')contact(4.912,8.331,floorY);
    else if(id==='untermieter')contact(6.168,3.535,floorY-.19);
    else if(id==='relais')contact(9.477,8.218,floorY);
    else contact(size*1.52,size,floorY-.01);
  }
  el.addEventListener('dblclick',event=>{
    const rect=el.getBoundingClientRect();
    const mouse=new THREE.Vector2((event.clientX-rect.left)*2/rect.width-1,1-2*(event.clientY-rect.top)/rect.height);
    const ray=new THREE.Raycaster();ray.setFromCamera(mouse,camera);
    const objects=[];
    scene.traverseVisible(o=>{if(o.isMesh&&o.parent!==floor)objects.push(o);});
    const hit=ray.intersectObjects(objects,false)[0];
    if(!hit)return;
    camera.position.add(new V().subVectors(hit.point,controls.target));
    controls.target.copy(hit.point);zoom(1.763);
  });
  return {
    scene,frame,zoom,light,resize,
    translate(delta) {
      controls.target.add(delta);camera.position.add(delta);controls.update();
    },
    render(changed){
      floor.visible=(camera.position.y-controls.target.y)>-.171;
      if(changed)renderer.shadowMap.needsUpdate=true;
      renderer.render(scene,camera);
    },
    clear(){resetLights();renderer.clear();}
  };
}
