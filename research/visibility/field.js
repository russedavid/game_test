"use strict";
const get=id=>document.getElementById(id);
const locations=[
  ["hotel","Hotel","Two buildings hide a narrow passage. Watch the wall beside the traveller and the shadow at his feet.",[4.0,59.676,6.752,6.872,12.484,24.128]],
  ["clock","Clock tower","Follow the kerb past the pickup. The roof, parked truck and bins occupy three different depths.",[2.756,52.428,15.12,14.252,26.144,19.712]],
  ["post","Post office","Look for the corner of the pavement, where the snowbank meets the roads.",[1.608,98.676,17.38,17.268,31.852,20.988]],
  ["cinema","Cinema","At close zoom, the coat and the wall behind it are nearly the same color.",[3.88,52.432,7.136,7.108,13.02,18.356]],
  ["alley","Junction","A passage branches between the cinema and two neighboring buildings. Which ways could he go?",[2.0,50.432,9.504,9.508,17.504,23.264]],
  ["corner","Hotel corner","The utility cable stays in front of the traveller. Only the building changes.",[3.368,96.572,8.148,7.252,13.384,23.732]]
];
const treatments=[
  ["design","Local fade","The foreground keeps its shape and some color. Detail subsides along the passage and returns toward the front of the building."],
  ["solid","Solid building","With correct depth and no intervention, the building completely hides the traveller."],
  ["trace","Traveller silhouette","The pale shape marks his exact position. Try to identify the direction of the next turn."],
  ["plain","Uniform fade","A single 46% opacity is applied to the whole foreground. Roofs, signs and windows compete with the street."],
  ["shade","Flat veil","A cool, uniform tone at the same 46% opacity. It quiets the texture but can lose the identity of the building."],
  ["removed","Building removed","The blocked street becomes easy to see. The edge of the space he cannot walk into becomes hard to read."]
];
const roofs=[
  ["hotel-0","Hotel","The valley seams of nine dormers and the four corners of the mansard meet continuously. Look either side of the antenna."],
  ["post-0","Post office","Follow the diagonal joint under the dormers. The original metal edge crossed the snow and stopped abruptly."],
  ["haus5-1","Five storeys","The triangular hip and the long pitch now share their edge. The dark sliver behind the dormer has closed."],
  ["haus3-0","Three storeys","The horizontal band on the main pitch has gone. The stone chimney collars sit above the ridge."],
  ["haus4-0","Flat roof","A single drift rises from the deck to the metal parapet. The rectangular strips and the gap across the boiler cover are gone."],
  ["rathaus-0","Town hall","The long hip meets four small gables and the clock tower. The surrounding architecture is retained."]
];
function buttons(target,data,action){
  return data.map(([key,name],i)=>{
    const el=document.createElement("button");
    el.type="button";el.textContent=name;
    if(target==="methods"){
      let counter=document.createElement("span");
      counter.textContent=i===0?"●":String(i).padStart(2,"0");
      counter.setAttribute("aria-hidden","true"); el.prepend(counter);
      if(!i){let label=document.createElement("small");label.textContent="In play";el.append(label);}
    }
    el.addEventListener("click",()=>action(i));
    get(target).append(el);
    return el;
  });
}
function mark(nodes,i){nodes.forEach((el,j)=>el.setAttribute("aria-pressed",String(i===j)));}
function initDivider(el){
  const input=el.querySelector("input");
  const update=()=>{
    el.style.setProperty("--cut",input.value+"%");
    input.setAttribute("aria-valuetext",input.value+"% left side");
  };
  input.addEventListener("input",update);update();
}
document.querySelectorAll(".plate").forEach(initDivider);
let place=0,choice=0,paired=false;
const cities=buttons("locations",locations,i=>{place=i;view();});
const methods=buttons("methods",treatments,i=>{choice=i;view();});
const buildings=buttons("roof-tabs",roofs,i=>roof(i));
function view(){
  const [tag,loc,description]=locations[place];
  const [key,name,reason]=treatments[choice];
  const [other,alt]=treatments[choice||3];
  const path="plates/"+tag+"-";
  get("image").src=path+(paired?"design":key)+".jpg";
  get("image").alt=loc+" · "+(paired?"Local fade":name);
  get("other").src=path+other+".jpg";
  get("full").href=path+key+".jpg";
  get("caption").textContent=description;get("note").textContent=reason;
  get("left").textContent=alt;
  get("versus").textContent=paired?"End comparison":choice===0?"Compare with uniform fade":"Compare with local fade";
  get("versus").setAttribute("aria-pressed",String(paired));
  get("display").querySelectorAll(".slice,.hair,input,.badges").forEach(el=>el.hidden=!paired);
  mark(cities,place);mark(methods,choice);
}
get("versus").addEventListener("click",()=>{
  paired=!paired;
  if(paired)get("drag").value=36;
  get("drag").dispatchEvent(new Event("input"));
  view();
});
function roof(i){
  const [stem,name,caption]=roofs[i];
  const [a,b]=get("roof-photo").querySelectorAll("img");
  a.src="plates/"+stem+"-after.jpg"; b.src="plates/"+stem+"-before.jpg";
  a.alt=name+" after repair";b.alt=name+" before repair";
  get("roof-note").textContent=caption;mark(buildings,i);
}
for(const [,name,,values] of locations){
  const tr=document.createElement("tr");
  const th=document.createElement("th");th.scope="row";th.textContent=name;tr.append(th);
  for(const v of values){const td=document.createElement("td");td.textContent=v.toFixed(1);tr.append(td);}
  get("figures").append(tr);
}
view();roof(0);
