import {Vector3} from 'three';
import {catalogue as book} from './catalogue.js';
import {model} from './loader.js';
import {makeStage} from './stage.js';
const $ = id=>document.getElementById(id);
const byId=new Map(book.map(o=>[o.id,o]));
const num=n=>String(n).padStart(2,'0');
const prefix='../../assets/';
let stage, current, epoch=0, raf=0, dirty=true, running=false, last=0;
function invalidate(){if(!raf)raf=requestAnimationFrame(tick);}
function changed(){dirty=true;invalidate();}
function tick(time) {
  raf=0;
  if(!stage||!current||$('stage').dataset.ready!=='yes')return;
  try {
    if(running && current.driver) {
      if(last)seek((current.phase+(time-last)/1000/current.driver.duration)%1,false);
      last=time;dirty=true;
      invalidate();
    }
    stage.render(dirty);dirty=false;
  } catch(e){fail(e);}
}
function stop(){
  running=false;last=0;
  $('play').setAttribute('aria-label','Play motion');
  $('play').querySelector('path').setAttribute('d','M3 1L15 8L3 15Z');
}
function fail(e){
  stop();
  $('stage').dataset.ready='error';
  $('progress').hidden=true;
  $('reason').textContent=e.message||String(e);
  $('failure').hidden=false;
  console.error(e);
}
function element(tag,parent,text,cls) {
  const el=document.createElement(tag);
  if(cls)el.className=cls;
  if(text!=null)el.textContent=text;
  parent.append(el);
  return el;
}
function button(parent,label,fn){
  const b=element('button',parent,label);
  b.addEventListener('click',()=>{try{fn(b);}catch(e){fail(e);}});
  return b;
}
function pressed(b,v){b.setAttribute('aria-pressed',String(v));}
function isOn(b){return b.getAttribute('aria-pressed')==='true';}
function toggle(parent,label,value,fn){
  const b=button(parent,label,b=>{const on=!isOn(b);fn(on,b);pressed(b,on);changed();});
  b.setAttribute('aria-label',label);pressed(b,value);return b;
}
function link(text,href) {
  const a=element('a',$('files'),text);
  a.href=href;a.target='_blank';a.rel='noopener';
}
function list(){
  let category,group;
  for(const [i,m]of book.entries()){
    if(category!==m.group){
      category=m.group;
      element('div',$('list'),category,'category');
      group=element('optgroup',$('model'));group.label=category;
    }
    const b=button($('list'),null,()=>select(m.id));
    b.dataset.asset=m.id;
    element('small',b,num(i+1));
    element('span',b,m.short||m.title);
    element('option',group,m.short||m.title).value=m.id;
  }
  $('model').onchange=e=>select(e.target.value);
}
function select(id){
  if(location.hash.slice(1)!==id)location.hash=id;
  else if(!current||current.info.id!==id)openModel(id);
}
function title(info){
  const i=book.indexOf(info);
  document.title=info.title+' · Eisenberg';
  $('model').value=info.id;
  for(const b of $('list').querySelectorAll('button')){
    const active=b.dataset.asset===info.id;
    b.setAttribute('aria-current',String(active));
    if(active)b.scrollIntoView({block:'nearest'});
  }
  $('key').textContent=num(i+1)+' / '+num(book.length)+'    ·    '+info.id;
  $('title').textContent=info.title;
  $('caption').textContent=info.detail;
  $('files').replaceChildren();
  const base=prefix+'models/'+info.id+'/';
  link('Blender',base+info.id+'.blend');link('GLB',base+info.id+'.glb');
  link('Brief',base+'prompt.txt');link('Raylib',base+'preview.png');
  if(info.still)link('In game','../../Gallery/Story/'+info.still+'.png');
}
function followFace() {
  if(!current?.head || current.info.views[current.view].label!=='Face')return;
  // Translate by the head's actual displacement from the previous pose.
  // The user's own zoom, pan and orbit survive a sit or a stand.
  const here=current.head.getWorldPosition(new Vector3());
  stage.translate(here.clone().sub(current.headPoint));
  current.headPoint.copy(here);
}
function showView(i,withPose=true) {
  if(!current)return;
  const v=current.info.views[i];
  current.view=i;
  stage.frame(v);
  if(current.head){current.headPoint.copy(current.headBind);followFace();}
  for (const [j,b] of Array.from($('angles').children).entries())pressed(b,i===j);
  if(withPose&&v.phase!=null)seek(v.phase);
}
function mounted(o,visible){
  const entry=current.models.get(o);
  if(!entry)throw new Error('No mounted component named '+o);
  entry.root.visible=visible;
}
function seek(p,pause=true){
  if(!current?.driver)return;
  if(pause)stop();
  p=Math.max(0,Math.min(1,p));
  current.phase=p;
  current.driver.apply(p);
  current.doors?.(p);
  followFace();
  if(current.standing)pressed(current.standing,false);
  $('time').value=Math.round(p*10000);
  $('time').style.setProperty('--played',p*100+'%');
  $('elapsed').value=(p*current.driver.duration).toFixed(2)+' s';
  for (const btn of $('marks').children)pressed(btn,Math.abs(Number(btn.dataset.at)-p)<.003);
  changed();
}
function play(){
  if(!current?.driver)return;
  if(running)return stop();
  if(current.phase>=.999)seek(0);
  running=true;last=0;
  $('play').setAttribute('aria-label','Pause motion');
  $('play').querySelector('path').setAttribute('d','M3 2H7V14H3ZM9 2H13V14H9Z');
  invalidate();
}
function timeline(driver,source){
  current.driver=driver;
  $('marks').replaceChildren();
  $('playback').hidden=!driver;
  if(driver){
    if(!(driver.duration>0))throw new Error('No motion for '+driver.id);
    $('take').textContent=source.take;
    for(const [text,at] of source.marks){
      const b=button($('marks'),text,()=>seek(at));b.dataset.at=at;
    }
    seek(source.start??0);
  }
}
function parts(){
  const {info,base,models}=current,id=info.id;
  const tray=$('parts');
  $('angles').replaceChildren();
  tray.replaceChildren();
  for(const [i,v] of info.views.entries()) button($('angles'),v.label,()=>showView(i));
  if (info.extras){
    for(const [other,pose] of info.extras){
      const entry=models.get(other);
      const mount=window.eisenbergIndex.models[other].mount;
      if(!mount||mount[0]!==window.eisenbergIndex.models[id].mount[0])throw new Error('No room mount for '+other);
      const [,x,y,z,yaw,scale]=mount;
      const actor=entry.root;
      actor.scale.setScalar(scale);actor.position.set(x,y,z);actor.rotation.y=yaw*Math.PI/180;
      actor.visible=other!=='untermieter';
      entry.apply(pose);
    }
  }
  timeline(info.take?base:null,info);
  if(info.group==='People'&&id!=='telefonistin'){
    current.standing=button(tray,'Stand',b=>{
      stop();pressed(b,true);base.apply(null);followFace();current.phase=0;
      $('time').value=0;$('time').style.setProperty('--played','0%');$('elapsed').value='Rest';
      for(const el of $('marks').children)pressed(el,false);
      changed();
    });
    current.standing.click();
  }
  if(info.portrait){
    const img=$('portrait').querySelector('img');
    const photo=info.portrait===true?'december/'+id:info.portrait;
    img.src=prefix+'illustration/'+photo+'.png';img.alt=info.title+', painted portrait';
    current.picture=toggle(tray,'Portrait',false,flag=>{$('portrait').hidden=!flag;});
    img.onerror=()=>{if(current?.info.id===id)fail(new Error('Cannot load the painted portrait for '+info.title));};
  }
  if(id==='vermittlung'){
    toggle(tray,'Seated operator',true,on=>mounted('telefonistin',on));
    toggle(tray,'Animal',true,on=>{
      mounted('aderbaum',on);
      timeline(on?models.get('aderbaum'):null,byId.get('aderbaum'));
    });
    timeline(models.get('aderbaum'),byId.get('aderbaum'));
  }
  if(id==='wohnung12'){
    toggle(tray,'Visitor',true,on=>mounted('helfer2',on));
    toggle(tray,'Case',true,on=>mounted('stimmen',on));
    toggle(tray,'Underfloor',false,on=>{
      mounted('untermieter',on);base.part('Carpet').visible=!on;
      timeline(on?models.get('untermieter'):null,byId.get('untermieter'));
      if(on)stage.frame({at:[-.36,.092,.04],w:5.972,h:4.618,pitch:1.147,yaw:-.41});
      else showView(current.view,false);
    });
  }
  if(id==='sortierraum'){
    toggle(tray,'Courier',true,on=>mounted('helfer1',on));
    toggle(tray,'Mailbag',true,on=>{base.part('District_bag').visible=on;});
  }
  if(id==='postwagen'){
    const leaves=['L','R'].map(side=>{
      const pivot=base.part('RearDoor_'+side);
      const track=base.clip.tracks.find(t=>t.name===pivot.name+'.quaternion');
      if(!track)throw new Error('Missing door track '+side);
      return {side,pivot,rotation:track.createInterpolant()};
    });
    const active=element('select',tray);
    active.setAttribute('aria-label','Moving doors as seen from the rear');
    // Blender names are left and right in the model's front elevation.
    // Cargo looks from the opposite end and reverses those screen sides.
    for(const [label,value] of [['Both doors','LR'],['Left only','R'],['Right only','L']])
      element('option',active,label).value=value;
    current.doors=phase=>{
      for(const {side,pivot,rotation} of leaves){
        const t=active.value.includes(side)?phase:0;
        pivot.quaternion.fromArray(rotation.evaluate(base.start+base.duration*t));
      }
    };
    active.onchange=()=>{current.doors(current.phase);changed();};
    toggle(tray,'Mailbag',true,on=>{base.part('Mailbag').visible=on;});
  }
  if(id==='aderbaum'){
    for(let i=1;i<=3;i++)toggle(tray,'Branch '+i,true,on=>{base.part('Branch_'+num(i)).visible=on;});
  }
  if(id==='stimmen'){
    const select=element('select',tray);select.setAttribute('aria-label','Cylinder number');
    const removed=new Set();
    for(let i=1;i<=40;i++){
      const opt=element('option',select,'Cylinder '+num(i));opt.value=String(i);
      base.part('Cylinder_'+num(i));
    }
    select.value='14';
    function update(){
      const n=Number(select.value);
      remove.textContent=removed.has(n)?'Return':'Remove';
      select.querySelectorAll('option').forEach((o,i)=>o.textContent='Cylinder '+num(i+1)+(removed.has(i+1)?' · out':''));
      const inside=40-removed.size-(!isOn(seat)&&!removed.has(14)?1:0);
      const status=removed.has(14)?'removed':isOn(seat)?'in its well':'on the cradle';
      $('caption').textContent=inside+' in the tray. No. 14 is '+status+'. '+(removed.size?removed.size+' removed from view.':'');
    }
    const remove=button(tray,'Remove',()=>{
      const n=Number(select.value), visible=removed.has(n);
      base.part('Cylinder_'+num(n)).visible=visible;
      if(visible)removed.delete(n);else removed.add(n);
      update();changed();
    });
    select.onchange=update;
    const record=base.part('Cylinder_14');
    const cradle={p:record.position.clone(),q:record.quaternion.clone()};
    const [x,y,z]=record.userData.Socket;
    const seat=toggle(tray,'Seat No. 14',false,(on,el)=>{
      if(on){record.position.set(x,z,-y);record.quaternion.identity();}
      else{record.position.copy(cradle.p);record.quaternion.copy(cradle.q);}
      pressed(el,on);
      removed.delete(14);record.visible=true;update();
    });
    toggle(tray,'Lid',true,on=>{base.part('Lid').visible=on;});
  }
  showView(0,false);
}
async function openModel(id){
  const version=++epoch,info=byId.get(id);
  stop();
  $('stage').dataset.ready='loading';
  $('progress').hidden=false;$('failure').hidden=true;$('portrait').hidden=true;
  $('playback').hidden=true;
  $('parts').replaceChildren();$('angles').replaceChildren();$('stats').textContent='';
  if(current){for(const m of current.models.values())m.dispose();current=null;}
  try{
    if(!info)throw new Error('Unknown model '+id);
    title(info);
    if(!stage)stage=makeStage($('canvas'),invalidate,fail);
    stage.clear();
    const ids=[id,...(info.extras||[]).map(a=>a[0])];
    $('progress').lastChild.nodeValue='Reading '+info.id+'.glb…';
    const result=await Promise.allSettled(ids.map(n=>model(n)));
    const error=result.find(r=>r.status==='rejected');
    if(error||epoch!==version){
      result.forEach(r=>{if(r.status==='fulfilled')r.value.dispose();});
      if(epoch!==version)return;
      throw error.reason;
    }
    const models=new Map(result.map(({value})=>[value.id,value]));
    current={models,base:models.get(id),info,phase:0,view:0};
    for(const m of models.values()) stage.scene.add(m.root);
    if (info.group==='People') {
      current.head=current.base.root.getObjectByName('head');
      if(!current.head)throw new Error(info.id+' is missing the head joint');
      current.headBind=current.head.getWorldPosition(new Vector3());
      current.headPoint=current.headBind.clone();
    }
    stage.light(info);parts();stage.resize();
    const data=window.eisenbergIndex.models[id];
    $('stats').textContent=data.triangles.toLocaleString('en-US')+' triangles   ·   '+(data.bytes/1048576).toFixed(1)+' MiB GLB';
    $('progress').hidden=true;$('stage').dataset.ready='yes';
    changed();
  }catch(e){if(version===epoch)fail(e);}
}
function fromHash(){return openModel(location.hash.slice(1)||book[0].id);}
list();
$('retry').onclick=()=>location.reload();
$('guide').onclick=()=>$('help').showModal();
$('play').onclick=play;
$('time').addEventListener('input',e=>seek(Number(e.target.value)/10000));
$('reset').onclick=()=>showView(0);
$('plus').onclick=()=>stage.zoom(1.31);
$('minus').onclick=()=>stage.zoom(1/1.31);
$('portrait').querySelector('button').onclick=()=>current?.picture?.click();
window.addEventListener('hashchange',fromHash);
window.addEventListener('keydown',event=>{
  if($('help').open||event.altKey||event.metaKey||event.ctrlKey||!current)return;
  if(event.key==='Escape'&&!$('portrait').hidden){current?.picture?.click();return;}
  if(event.target.matches('select,input,textarea'))return;
  if(event.key==='0')showView(0);
  else if(event.code==='Space'&&!event.target.matches('button,a'))play();
  else if(event.key==='ArrowRight'||event.key==='ArrowLeft'){
    const i=book.indexOf(current.info),step=event.key==='ArrowRight'?1:-1;
    select(book[(i+book.length+step)%book.length].id);
  }else return;
  event.preventDefault();
});
document.addEventListener('visibilitychange',()=>{last=0;});
fromHash();
