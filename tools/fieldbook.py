"""Compose the offline report from Markdown chapters and game stills."""
from pathlib import Path
import markdown, html, re
from collections import Counter

root=Path(__file__).resolve().parents[1]
folder=root/'research'

def chapter(name):
    text=(folder/(name+'.md')).read_text()
    return markdown.markdown(text,extensions=['tables','sane_lists'])

source=chapter('Disco-Elysium-production').replace('<h1>','<h2>').replace('</h1>','</h2>')
running=chapter("Running").split("<h2>",1)[1]
direction=chapter('Eisenberg-art-direction').split('<h2>',1)[1]
direction='<h2>'+direction.replace('href="index.html#','href="#')
direction=direction.replace('<h2>How a stride unfolds', '<h2 id="stride-notes">How a stride unfolds')
def still(src,caption):
    return f'<figure><a href="{src}"><img alt="{html.escape(caption)}" loading="lazy" src="{src}"></a><figcaption>{caption}</figcaption></figure>'

direction=direction.replace('<h2>People at three distances',still('../Gallery/Residents.png','The traveller and the six resident rigs, rendered in the model viewer.')+'<h2>People at three distances')
direction=direction.replace('<h2>What changed in the physical world',still('../Gallery/Conversation.png','A resident at the hotel entrance, with his painted conversation portrait.')+'<h2>What changed in the physical world')
direction+=still('../Gallery/06-Reception.png','Winter window light crosses the floor of the rebuilt hotel lobby.')

def closeup(name,title,caption):
    path='../Gallery/Detail/'+name
    return f"""<figure><div class="split">
    <img src="{path}.png" alt="{title} after the changes">
    <img class="raw" src="{path}-0.4.png" alt="{title} before the changes">
    <span class="chip">0.4 &nbsp; Before</span><span class="chip end">0.12.2 &nbsp; After</span><i></i>
    <input type="range" min="0" max="100" value="40" aria-label="Compare {title}" oninput="this.parentElement.style.setProperty('--cut',this.value+'%')"></div>
    <figcaption><strong>{title}.</strong> {caption} &nbsp; <a href="{path}-0.4.png">Before</a> · <a href="{path}.png">After</a></figcaption></figure>"""

detail=still('../Gallery/Footwork.png','One idle breath, a walking heel strike and a jog in flight. All four stills use the 3D play camera at its closest zoom.')
detail+=closeup('Markt','At the bus','Look for the soles, the coat seams and the prints crossing the headlights. The paint layer contributes broad areas of colour. The road and the vehicle supply the fine detail.')
detail+=closeup('Hotel','Hotel entrance','Follow the snow along the entrance canopy, the brickwork and the reflections in the parked car. The traveller and resident each have their own resting stance.')
detail+=closeup('Curb','Along the gutter','The plough ridges now meet the asphalt. Snow fills the triangular gaps between banks while the drain and the paving joints stay visible.')

layout=[r.split()[0] for r in (root/'assets/scenes/town.txt').read_text().splitlines() if r.strip() and not r.startswith('#')]
cards=''
for m,count in Counter(layout).items():
    path=root/'assets/models'/m
    assert (path/'preview.png').is_file()
    brief=next(b for b in ('revision-14','revision-13','revision-12','revision-11','revision-10','revision-09','revision-08','revision-07','revision-06','revision-05','revision-04','revision-02','prompt') if (path/(b+'.txt')).exists())
    link='../assets/models/'+m+'/'
    cards+=f'''<article data-name="{m}"><a href="{link}preview.png"><img loading="lazy" src="{link}preview.png" alt="{m}"></a>
    <div><b>{m}</b> <small>× {count}</small></div>
    <p><a href="{link}{m}.blend">Blender</a> &nbsp; <a href="{link}{m}.glb">GLB</a> &nbsp; <a href="{link}{brief}.txt">Brief</a></p></article>'''
page='''<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Eisenberg | Winter light</title>
<style>
*{box-sizing:border-box}html{background:#10151a;color:#e5dfd3;scroll-behavior:smooth}body{margin:0;font:19px/1.64 Georgia,serif}
header,main,footer{width:min(93vw,1390px);margin:auto}header{padding:3.2em 0 1em}h1,h2,h3{font-weight:normal;line-height:1.15}
h1{font-size:clamp(53px,8.2vw,115px);letter-spacing:-.06em;margin:.22em 0 .26em}h2{font-size:clamp(31px,4.2vw,52px);margin:1.6em 0 .6em;letter-spacing:-.035em}
h3{font-size:1.45em;margin:1.7em 0 .6em}a{color:#e2b779;text-decoration:underline;text-decoration-color:#7e6747;text-underline-offset:.21em}
a:hover,a:focus{color:#ffdc99}header p{font-size:clamp(19px,2vw,27px);line-height:1.45;max-width:880px;margin:0 0 1em;color:#c0c7c8}
nav,small,figcaption,.eyebrow,footer,input,article p,.chip{font:600 12px/1.5 -apple-system,BlinkMacSystemFont,Arial,sans-serif;letter-spacing:.12em;text-transform:uppercase;color:#a8bbc0}
.eyebrow{color:#edb871}.eyebrow:before{content:"";display:inline-block;width:48px;border-top:1px solid currentColor;vertical-align:middle;margin-right:18px}
nav{display:flex;gap:24px;flex-wrap:wrap;border-top:1px solid #414646;padding:1.1em 0}
.split{position:relative;isolation:isolate;aspect-ratio:16/9;--cut:40%;overflow:hidden}
.split img,.split input{position:absolute;inset:0;width:100%;height:100%;margin:0}.split .raw{clip-path:inset(0 calc(100% - var(--cut)) 0 0)}
.split input{opacity:0;cursor:ew-resize;z-index:3}.split:focus-within{outline:2px solid #e4b476}
.split i{position:absolute;border-left:2px solid #dfceaf;height:100%;top:0;left:var(--cut)}
.split i:after{content:"↔";position:absolute;top:50%;left:0;transform:translate(-50%,-50%);background:#f1d6a8;color:#131b22;padding:4px 10px}
.chip{position:absolute;top:14px;left:15px;background:#10151ad9;padding:8px 11px;color:#eee9de}
.chip.end{right:15px;left:auto}
section{max-width:830px;margin:4em auto}section+section{border-top:1px solid #565956;padding-top:3em}
figure{margin:2.4em 0 1em}img{display:block;width:100%}figcaption{margin-top:.8em;letter-spacing:.07em;text-transform:none;font-size:14px;font-weight:400}
table{border-collapse:collapse;font:16px/1.5 -apple-system,Arial,sans-serif}td,th{border-bottom:1px solid #3d4448;vertical-align:top;padding:.9em .7em;text-align:left}
th{background:#1b242c;color:#d8bb8b}td:first-child{min-width:110px;color:#d8bb8b}strong{color:#ecc68d}
#library{max-width:none}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(225px,100%),1fr));gap:28px 16px}
article div{display:flex;align-items:baseline;justify-content:space-between;margin-top:5px}article b{font-weight:400;font-size:22px}article p{margin-top:5px;font-size:11px}footer{padding-bottom:55px}
@media(max-width:720px){body{font-size:17px}table{display:block;overflow:auto}header{padding-top:2em}.grid{grid-template-columns:1fr 1fr}article p{letter-spacing:0}.chip{font-size:9px}}
#tailoring{max-width:1290px}#tailoring .split{aspect-ratio:3024/1320}#tailoring p{max-width:800px}#motion,#detail{max-width:1120px}#motion .split{aspect-ratio:1732/1335}#motion p{max-width:770px}#detail p{max-width:770px}
</style><header><div class="eyebrow">Eisenberg &nbsp; / &nbsp; Art study &nbsp; 12</div>
<h1>Winter light</h1><p>A study of how Disco Elysium stages people in painted streets, and what happened when we applied those lessons to a snowbound valley in 1984.</p>
<nav><a href="visibility/index.html">Behind the hotel</a><a href="#tailoring">The traveller</a><a href="#motion">Walk and jog</a><a href="#detail">Before and after</a><a href="#sources">The research</a><a href="#practice">The rebuild</a><a href="#library">MODEL_COUNT editable models</a><a href="Choice-and-consequence.html">Choice and consequence</a><a href="Dialogue.html">Dialogue study</a><a href="../docs/Objects.html">Story objects</a><a href="../assets/README.md">Workflow</a></nav></header>
<main>
<div class="split"><img src="../Gallery/03-Markt.png" alt="Paint layer on"><img class="raw" src="../Gallery/Raw.png" alt="Original 3D lighting">
<span class="chip">3D lighting</span><span class="chip end">With paint</span><i></i>
<input type="range" min="0" max="100" value="40" aria-label="Reveal the underlying 3D lighting" oninput="this.parentElement.style.setProperty('--cut',this.value+'%')"></div>
<figcaption>Drag across the image or use the arrow keys. Both sides show the same frame of Eisenberg. Press F2 in play to make this comparison while moving.</figcaption>
<section id="tailoring"><div class="eyebrow">Fitting room &nbsp; / &nbsp; Traveller</div>
<h2>How the wool hangs</h2>
<p>At rest, follow the line from the shoulder to the wrist. During the jog, the wool draws tight over the outside of the elbow and folds on the inside. The scarf sits high under the jaw.</p>
<figure><a href="../Gallery/Detail/Upper-back.png"><img src="../Gallery/Detail/Upper-back.png" alt="The traveller from behind in two versions, standing above and jogging below"></a>
<figcaption>The right column shows how the wool falls across the shoulder blades, with a soft fold just behind each sleeve. The two rows use matching camera angles and poses in each version.</figcaption></figure>
<div class="split"><img src="../Gallery/Detail/Traveller.png" alt="Single-breasted coat in four views">
<img class="raw" src="../Gallery/Detail/Traveller-0.11.png" alt="Previous shoulder and waist in four views"><i></i>
<input type="range" min="0" max="100" value="40" aria-label="Compare coat silhouettes" oninput="this.parentElement.style.setProperty('--cut',this.value+'%')"></div>
<figcaption><a href="../Gallery/Detail/Traveller-0.11.png">0.11 · Previous</a> &nbsp; / &nbsp; <a href="../Gallery/Detail/Traveller.png">0.12.2 · Revised</a> &nbsp; Drag the divider to compare matched views.</figcaption>
<figure><div class="split" style="aspect-ratio:2346/1790"><img loading="lazy" src="../Gallery/Detail/Wool.png" alt="The coat at rest and in a jog">
<img class="raw" loading="lazy" src="../Gallery/Detail/Wool-0.11.png" alt="Previous sleeves in the same poses"><i></i>
<input type="range" min="0" max="100" value="40" aria-label="Compare the bend at the elbow" oninput="this.parentElement.style.setProperty('--cut',this.value+'%')"></div>
<figcaption><a href="../Gallery/Detail/Wool-0.11.png">0.11 · Previous</a> &nbsp; / &nbsp; <a href="../Gallery/Detail/Wool.png">0.12.2 · Revised</a> &nbsp; The <a href="../Gallery/Detail/Running-sleeve.png">upper sleeve in profile</a> keeps its depth through the bend. The cuff draws back about four centimetres.</figcaption></figure>
<figure><a href="../Gallery/Tailoring.png"><img loading="lazy" src="../Gallery/Tailoring.png" alt="Two fittings with matched stills of the resting figure, jog, collar and face"></a>
<figcaption>The lower row shows the revised elbow, <a href="../Gallery/Detail/Collar.png">lower collar</a> and <a href="../Gallery/Detail/Portrait.png">head</a>. <a href="../assets/models/traveller/traveller.blend">Blender</a> · <a href="../assets/models/traveller/traveller.glb">GLB</a> · <a href="../assets/models/traveller/revision-14.txt">Brief</a></figcaption></figure>
<figure><div class="split" style="aspect-ratio:2346/1790"><img loading="lazy" src="../Gallery/Detail/Back.png" alt="Revised coat from behind, including walking and jogging">
<img class="raw" loading="lazy" src="../Gallery/Detail/Back-0.12.1.png" alt="Previous coat from behind"><i></i>
<input type="range" min="0" max="100" value="40" aria-label="Compare how the back moves" oninput="this.parentElement.style.setProperty('--cut',this.value+'%')"></div>
<figcaption><a href="../Gallery/Detail/Back-0.12.1.png">0.12.1 · Previous</a> &nbsp; / &nbsp; <a href="../Gallery/Detail/Back.png">0.12.2 · Revised</a> &nbsp; The back seam holds together over the seat, with a short overlap at the hem.</figcaption></figure></section>
<section id="motion"><div class="eyebrow">Movement &nbsp; / &nbsp; Side view</div>
<h2>Where the weight goes</h2>
<p>Watch the traveller’s shoulders relative to his hips and the position of the trailing heel. Drag across the same points in the stride to compare the two builds.</p>
<div class="split"><img src="../Gallery/Stride.png" alt="Current walk and jog in profile">
<img class="raw" src="../Gallery/Detail/Stride-0.6.2.png" alt="Previous walk and jog in profile">
<i></i><input type="range" min="0" max="100" value="40" aria-label="Compare old and new stride poses" oninput="this.parentElement.style.setProperty('--cut',this.value+'%')"></div>
<figcaption><a href="../Gallery/Detail/Stride-0.6.2.png">Left · 0.6.2</a> &nbsp; / &nbsp; <a href="../Gallery/Stride.png">Right · 0.12.2</a> &nbsp; The top row shows walking. The bottom row shows jogging.</figcaption>
<figure><a href="../Gallery/Jog.png"><img src="../Gallery/Jog.png" loading="lazy" alt="One running cycle at five matching phases"></a>
<figcaption>At 3.05 metres per second, the old pose above and the revised pose below. <a href="#running-data">See the measurements</a>.</figcaption></figure>
<figure><a href="../Gallery/Run-study.png"><img src="../Gallery/Run-study.png" loading="lazy" alt="Interactive running viewer in Eisenberg"></a>
<figcaption>F7 opens the running study. Pause, step or drag the timeline. Lean offset and arm swing follow the traveller back into town for the session.</figcaption></figure></section>
<section id="running-data"><div class="eyebrow">Measured motion &nbsp; / &nbsp; Jog</div><h2>'''+running+'''</section>
<section id="detail"><div class="eyebrow">December 1984 &nbsp; / &nbsp; Close views</div>
<h2>Weight on the pavement</h2>
<p>The old breathing pose carried the shoes sideways by 10.2 cm. A 12-second check of the revised figure measured no sideways travel. The chest and head can move while the heels and toes stay planted. In motion, the knee bends to meet the ankle. A jog includes a moment with both shoes clear of the road.</p>
<p>Drag the dividers to compare the same game camera in two builds. Open either still to inspect it at full size.</p>'''+detail+'''</section>
<section id="sources"><div class="eyebrow">01 &nbsp; / &nbsp; Sources and frame studies</div>'''+source+'''</section>
<section id="practice"><div class="eyebrow">02 &nbsp; / &nbsp; Eisenberg in practice</div>'''+direction+'''</section>
<section id="library"><div class="eyebrow">03 &nbsp; / &nbsp; Asset catalogue</div>
<h2>MODEL_COUNT models, one district</h2>
<p>Open a still for a closer look. Each entry links to its editable source, the live game mesh and its brief. Counts show placements in the scene file.</p>
<div class="grid">'''+cards+'''</div></section></main><footer><a href="#">Back to the beginning</a> &nbsp; / &nbsp; <a href="../assets/ART-CREDITS.md">Credits and paint prompts</a></footer></html>'''
page=page.replace("MODEL_COUNT",str(len(set(layout))))
for link in re.findall(r'(?:src|href)="([^"]+)"',page):
    if not link.startswith(('http','#')): assert (folder/link).exists(),link
(folder/'index.html').write_text(page)
print('Field guide includes',len(set(layout)),'masters and',len(layout),'placements.')
