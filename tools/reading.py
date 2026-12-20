"""Rebuild the locally linked reading copies. Source prose stays in Markdown."""
from html import escape, unescape
from pathlib import Path
import re
import json
from urllib.parse import urlsplit, unquote

import markdown

root = Path(__file__).resolve().parents[1]
pages = [
    ("docs/Playing", "Playing", "Player guide"),
    ("research/Choice-and-consequence", "Choice and consequence", "Research"),
    ("research/Dialogue", "Dialogue in context", "Dialogue study"),
    ("docs/Continuity", "What the town knows", "Story notes"),
    ("docs/Authoring", "Writing and Story Desk", "Workshop"),
    ("docs/Objects", "Objects and models", "Art ledger"),
    ("docs/Testing", "Testing and release", "Reproduction"),
    ("research/Readability-and-dread", "Reading the fight", "Lighting and timing"),
    ("docs/Night", "Before six", "Horror and art"),
]
css = (root / "tools/reading.css").read_text()
script = """
document.documentElement.classList.add('js')
const toggle=document.querySelector('.navtoggle'),nav=document.querySelector('.side')
toggle.onclick=()=>{
 const expanded=nav.classList.toggle('expanded')
 toggle.setAttribute('aria-expanded',expanded)
 toggle.textContent=expanded?'Close':'Contents'
}
const marks=[...document.querySelectorAll('.parts a')].map(a=>[a,document.getElementById(a.hash.slice(1))])
const progress=document.getElementById('progress')
function position(){
 let current
 for(const [a,h] of marks)if(h&&h.getBoundingClientRect().top<innerHeight*.3)current=a
 for(const [a] of marks){if(a===current)a.setAttribute('aria-current','location');else a.removeAttribute('aria-current')}
 const length=Math.max(document.documentElement.scrollHeight-innerHeight,1)
 progress.style.transform='scaleX('+Math.min(1,Math.max(0,scrollY/length))+')'
}
window.addEventListener('scroll',position,{passive:true})
window.addEventListener('resize',position)
position()
document.querySelectorAll('.gallery').forEach(figure=>{
 const pic=figure.querySelector('img'),link=figure.querySelector('a'),text=figure.querySelector('figcaption')
 const buttons=figure.querySelectorAll('button')
 buttons.forEach(btn=>btn.onclick=()=>{
   buttons.forEach(b=>b.setAttribute('aria-pressed',b===btn))
   pic.src=link.href=btn.dataset.url
   text.textContent=pic.alt=btn.dataset.text
 })
})
"""

def figure(src,alt):
    return f'<figure><a href="{src}"><img loading="lazy" src="{src}" alt="{alt}"></a><figcaption>{alt}</figcaption></figure>'

def strip(rows):
    buttons=[]
    for i,(label,pic,caption) in enumerate(rows):
        src=f'../Gallery/Story/{pic}.png'
        buttons.append(f'<button type="button" aria-pressed="{str(i==0).lower()}" data-url="{src}" data-text="{escape(caption)}">{escape(label)}</button>')
    src=f'../Gallery/Story/{rows[0][1]}.png'
    alt=escape(rows[0][2])
    return (f'<figure class="gallery"><div class="tabs">{"".join(buttons)}</div>'
            f'<a href="{src}"><img loading="lazy" src="{src}" alt="{alt}"></a>'
            f'<figcaption aria-live="polite">{alt}</figcaption></figure>')

def before_heading(body,pattern,attachment):
    at=re.search(r'<h2[^>]*>'+pattern,body)
    if at is None:
        raise ValueError("Could not find "+pattern)
    return body[:at.start()]+attachment+body[at.start():]

def illustrate(body,stem):
    if stem=='Night':
        body=before_heading(body,'Where the spare',strip([
            ('Two tickets','Cloakroom','Look under the footlights after the image breaks through.'),
            ('In the dark','AcrossAisle','Move the near check while holding Space. The far check stays where it was.'),
            ('In the light','TwoCorners','A tear in the light removes the same corner from both.'),
            ('At the seats','Receipt084','Hand a check to the usher for a way past the hand.'),
        ]))
        body=before_heading(body,'Three walks',strip([
            ('A change at Markt','Stag','Standing still, running and making another noise have different outcomes.'),
            ('A guest','Mirror','The mirror has changed. There is a choice to make at the hearth.'),
            ('A rescue','Franz','The projectionist has a spare key. His slipper is still missing.'),
            ('Under the ridge','OverValley','The shape on the horizon is already visible from the valley view.')
        ]))
        body=before_heading(body,'Where the spare',strip([
            ('Stalls','Auditorium','Enter through the front of the Kino. The controls and stairs are on opposite sides.'),
            ('House dark','HouseDark','The moths leave the shades and take to the beam.'),
            ('Work light','RedLamp','The red lamp draws the moths to the back.'),
            ('The cloth','Reaching','Ten fingers move out into the room.'),
            ('Front row','UsherDetail','The curtain masks the image and the key is within reach.'),
            ('Booth','Booth','Four different stations around the projector.'),
            ('The gate','GateDetail','The strip of film grows a mouth.'),
            ('Align','Splicer','Follow the white bars to the blade.'),
            ('Cut','Cut','A safe cut with the brake latched.')
        ]))
        body=before_heading(body,'Reading the physical',strip([
            ('The exchange','Exchange','The operator is sitting at the centre bank.'),
            ('Cord animal','SwitchDetail','Three live branches have grown through the left bank.'),
            ('Cut one','SecondPair','Two pairs remain.'),
            ('Follow','TraceWire','Press L to illuminate the route of the live pair.'),
            ('Sorting','Sorting','The bag and van are still present.'),
            ('After 17.40','EmptyHatch','The shutter is down. The van is on the road.'),
            ('Interception','VanOpen','The two rear doors open when the bag is released.'),
            ('The drift','QuietSnow','The same bend before the snowbank opens.'),
            ('Combs','OpenSnow','Three slabs have lifted and exposed the feeding fan.'),
            ('Upper pass','Relay','The splices have been cut but the second print is in the van.'),
            ('Amber lamp','Signal','The stop signal is lit and the sky clears.')
        ]))
        body=before_heading(body,'What counts',strip([
            ('No. 12','Flat','The landing leads through the sitting room to the improvised darkroom.'),
            ('The woman','Visitor','The same button that the courier wears.'),
            ('The rug','FloorDetail','Translucent skin where the rug used to be. The white ring marks a real pressure site.'),
            ('The key','OpenDoor','The latch and panel open together.'),
            ('Enlarger','Exposure','The paper is in the bath. Lift while the indicator is inside the brass marks.'),
            ('Custody','Proof','These prints can be handed to Liese.'),
            ('The original','Cylinders','Forty numbered wells. One is empty.'),
            ('Matching','Groove','Two brass bands and the rim scratch are aligned.'),
            ('Returned','ReturnedCase','The loose cylinder has been put away. The lid is shut.')
        ]))
        body=before_heading(body,'Editing the rooms',strip([
            ('Intact','Matinee','The sealed print at six.'),
            ('At a cost','Price','A film destroyed in solvent can take the voices with it.'),
            ('Lost','Doom','The second print was still at large.'),
            ('After six','LastStreet','The shadow is overhead. People have stopped walking.'),
            ('The telephone','AfterTone','Service is over. The local text has changed.'),
            ('Last showing','LastShow','One frame of the auditorium is projected back onto its own screen.')
        ]))
    if stem=='Readability-and-dread':
        start=body.index('<figure><a href="../Gallery/Story/Before-Windup.png"')
        end=body.index('</figure>',body.index('Story/Windup.png',start))+len('</figure>')
        compare=strip([
           ('Old windup','Before-Windup','The snow and the shoulder formerly shared the street values.'),
           ('New windup','Windup','Both edges can be followed down to the timing cue.'),
           ('Old reversal','Before-Right','The raised knife crosses the snowy skyline.'),
           ('New reversal','Right','The hand remains bright against the dark roof.'),
           ('Old guard','Before-Guard','The elbow blends with the middle distance.'),
           ('New guard','Guard','A dark seam separates the fighters even where their edges meet.')
        ])
        body=body[:start]+'<div class="values"><label><input type="checkbox"> View in greyscale</label>'+compare+'</div>'+body[end:]
    if stem=='Dialogue':
        body=before_heading(body,r'1\. What',strip([
            ('First contact','BlueCap','Three things an otherwise unbriefed traveller can say on approaching the man at the stop.'),
            ('The price','RoomPrice','The answer leaves room to economise, get warm or thank him.'),
            ('Follow up','OneNight','A question about price gives the local a reason to mention a weekly rate.')
        ]))
        body=before_heading(body,r'3\. Let',strip([
            ('Dieter','Saturday','The driver identifies the man who asked after his missing passenger.'),
            ('Falk','Pickup','Only now is there a specific passenger to ask about.'),
            ('The name','Reaction','Falk reacts to a tentative identification. He has not told you the visitor’s name.'),
            ('A boundary','StepBack','This is after the traveller has blocked the way. There is still a chance to back off.')
        ]))
        body=before_heading(body,r'10\. The right',figure('../Gallery/Story/Marta.png','The question comes after the player has asked about the paper and offered to listen.'))
        body=before_heading(body,r'13\. An editor',strip([
            ('Read','Windup','Falk shifts his weight. The traveller’s shoulder is in the foreground.'),
            ('Change sides','Right','The blade moves wide to the opposite side.'),
            ('Duck','Duck','A sweep goes over the traveller’s head.'),
            ('Guard','Guard','The empty hand can be guarded.'),
            ('Counter','High','A clean slip and a high counter can earn an uppercut.')
        ]))
    if stem=='Playing':
        body=before_heading(body,'What you know',strip([
            ('Street','Map','The four businesses on the local map have separate counters.'),
            ('Window','TestRadio','The selector outside the radio shop can be turned from the pavement.'),
            ('A mark','Cafe','Coffee at the serving window takes two minutes.'),
        ]))
        body=body.replace(figure('../Gallery/Story/Windup.png','A late movement cue. The small tick in the timing bar marks when to move'),strip([
            ('Ready','Knife','T changes timing. Tab toggles cues. Enter starts the encounter.'),
            ('Slip','Windup','The vertical mark on the bar signals when to move.'),
            ('Counter','Aim','His guard is low. Hold Up to aim high.'),
            ('Sweep','Sweep','Double-tap Down for a high sweep.'),
            ('Guard','Guard','Hold Down to guard a shove.'),
            ('Controls','DuelControls','Press H in the fight to see this reminder.')
        ]))
    if stem=='Testing':
        body=before_heading(body,'Repeat the checks',strip([
            ('Booth','EveningBooth','He has been hurt in view of the driver. The man on the line has not identified himself.'),
            ('Gauge','EveningThree','He can ask the man from number twelve about the marks.'),
            ('Witness','EveningWitness','The man who ran both reels can give an account of what he tried.'),
            ('Name','EveningAdmission','The directory and service sheet support a direct challenge.'),
            ('Pickup','EveningDispatch','The spare is still on the editing bench. Three minutes until collection.'),
            ('Third cut','EveningStill','At 17.29 the machine stops. The rest of the investigation is still open.'),
            ('Warning','EveningBoy','The operator can keep the boy on the line.'),
            ('Evidence','EveningCustody','Liese agrees to hold the prints.'),
            ('Six','EveningEnd','The operator and the reporter both affect the outcome.'),
            ('Last lines','EveningEnd2','The man who lost time can tell somebody he was frightened.')
        ]))
    if stem=='Objects':
        cards='<div class="sheet">'
        for base,name in [('hinten','Falk'),('grau','Gerda'),('voss','The tenant'),('klingel','Private entrance'),
                          ('abzweig','Junction box'),('fernrohr','Telescope'),('loeffel','Spoon tin'),
                          ('wartehase','Snow hare'),('messer','Clasp knife')]:
            ref='../assets/models/'+base+'/preview.png'
            cards+=f'<a href="{ref}"><img src="{ref}" loading="lazy" alt="{name}"><span>{name}</span></a>'
        body=before_heading(body,'What a player',cards+'</div>')
    if stem=='Continuity':
        body=before_heading(body,'Who can tell',strip([
            ('Before the shock','Call314','The voice starts again. The caller can ask for a name or listen.'),
            ('Contact','Receiver','The first sensation and the amount of Sanity lost are in the same frame.'),
            ('Back at Markt','Awake','A hand goes up to the ear. The driver comes over from the bus.'),
            ('At the glass','Witness','Two witnesses can see the same accident without hearing the voice.'),
            ('A gap','Missing','A blue initial on a handkerchief leaves a question for somebody nearby.'),
            ('A message','ToReception','After a request, the driver sets out for the hotel.'),
            ('Three marks','ThreePits','Use the edge of the bus ticket to copy the spacing under each scratch.'),
            ('Earlier sketch','PriorDrawing','A witness measured the previous damage. Only two of today’s marks were there.'),
            ('At the hotel','ReceptionWarning','A delayed report reaches the desk.'),
            ('At the exchange','OpenReceiver','A spare receiver lets the operator check the hook.'),
            ('The appointment','MissingMeeting','Somebody knows why the traveller came to number twelve.'),
        ]))
        start=body.index('<figure><a href="../Gallery/Story/Shutter.png"')
        end=body.index('</figure>',body.index('ShutterLater.png',start))+len('</figure>')
        body=body[:start]+strip([
            ('Through the lens','Edge','The white points are still visible above the pass.'),
            ('Brass down','Shutter','The maker’s stamp, three screw heads and a much older set of scratches are visible.'),
            ('Three seconds later','ShutterLater','The edge crosses the mark nearest the rim.'),
            ('Compare','Sketches','Both observations are now available to compare.'),
            ('Remove the ocular','Removed','This is a physical intervention. Nobody else can take a reading here.')
        ])+body[end:]
    if stem=='Choice-and-consequence':
        body=before_heading(body,r'1\. Start',figure('../Gallery/Story/Start.png','Markt at the beginning of a run. The man in the blue cap is on the pavement opposite the bus.'))
        body=before_heading(body,r'3\. Build',strip([
            ('Read','Newspaper','The player can read the display copy or buy a portable copy for a mark.'),
            ('Connect','Switchboard','The selected socket and the actual plug are independent until the player confirms the move.'),
            ('Infer','Compare','Only observations the traveller has made can be selected.'),
            ('Ask','Marta','The offer to stay and listen can be accepted without choosing one of the written answers.')
        ]))
        body=before_heading(body,r'11\. Audit',strip([
            ('Ready','Knife','The player can ask for slower timing or break away.'),
            ('Read','Windup','The shoulders and timing line give a late cue.'),
            ('Slip','Slip','Weight moves away from the line of attack.'),
            ('Opening','Counter','The opportunity to counter lasts a fraction of a second.'),
            ('Counter','Impact','Balance drops as the opponent recoils.')
        ]))
    return body

def write_page(n):
    name,label,kind=pages[n]
    src=root/(name+'.md')
    dest=src.with_suffix('.html')
    md=markdown.Markdown(extensions=['tables','fenced_code','sane_lists','toc'])
    body=md.convert(src.read_text())
    body=re.sub(r'<p><img alt="([^"]*)" src="([^"]+)"\s*/?></p>',lambda m:figure(m[2],m[1]),body)
    body=body.replace('<table>','<div class="scroll" tabindex="0"><table>').replace('</table>','</table></div>')
    body=illustrate(body,src.stem)
    def other(m):
        if any(Path(k).name+'.md'==Path(m[1]).name for k,_,_ in pages):
            return 'href="'+m[1][:-3]+'.html'
        return m[0]
    body=re.sub(r'href="([^"#]+\.md)(?="|#)',other,body)
    contents=''
    for heading in md.toc_tokens[0]['children']:
        contents+=f'<a href="#{heading["id"]}">{escape(unescape(heading["name"]))}</a>'
    nav=''
    for i,(link,title,_) in enumerate(pages):
        current=' aria-current="page"' if i==n else ''
        nav+=f'<a{current} href="../{link}.html"><small>{i+1:02}</small>{title}</a>'
    next_name,next_label,_=pages[(n+1)%len(pages)]
    next_link=f'<a href="../{next_name}.html">{next_label} &nbsp; →</a>'
    if n==0:
        next_link='<a href="../docs/Continuity.html">Writer’s notes with spoilers &nbsp; →</a>'
    page=f"""<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{label} · The Name on the Bell · Eisenberg</title>
<style>{css}</style></head>
<body><aside>
<button class="navtoggle" type="button" aria-expanded="false" aria-controls="side">Contents</button>
<a class="tag" href="../docs/Playing.html">Eisenberg &nbsp; / &nbsp; 1984</a>
<a class="book" href="../docs/Playing.html">The Name on the Bell</a>
<div id="side" class="side"><nav aria-label="Casebook">{nav}</nav><hr>
<h2>On this page</h2><nav aria-label="On this page" class="parts">{contents}</nav>
<hr><details {'' if n==0 else 'open'}><summary>Author tools · spoilers</summary><nav aria-label="Workshop">
<a href="../docs/Replays.html">Compare cases ↗</a><a href="../docs/Dialogue.html">Read exchanges ↗</a><a href="../docs/Story-atlas.html">Story atlas ↗</a><a href="../docs/Story-atlas.html#time">Street clock ↗</a>
<a href="../docs/Story-atlas.html#gaps">Inside a blackout ↗</a><a href="../research/index.html#library">Model catalogue ↗</a></nav></details></div></aside>
<main><div id="progress"></div><article><div class="headnav"><span>{kind} &nbsp; / &nbsp; {n+1:02}</span>
<a href="{src.name}">Markdown source ↗</a></div>
{body}
<footer><a href="#top">↑ &nbsp; Back to top</a>{next_link}</footer></article></main>
<script>{script}</script></body></html>"""
    dest.write_text(page.replace('<body>','<body id="top">'))
    return dest

def validate(destinations):
    targets={}
    count=0
    for dest in destinations:
        for ref in re.findall(r'(?:href|src|data-url)="([^"]+)"',dest.read_text()):
            parsed=urlsplit(unescape(ref))
            if parsed.scheme or parsed.netloc:
                continue
            target=(dest.parent/unquote(parsed.path)).resolve() if parsed.path else dest
            if not target.exists():
                raise ValueError(f'{dest.name}: missing {ref}')
            if parsed.fragment and target.suffix=='.html':
                if target not in targets:
                    targets[target]=set(re.findall(r'\bid="([^"]+)"',target.read_text()))
                    if target==root/'docs/Dialogue.html':
                        data=json.loads(target.read_text().split('id="runs">',1)[1].split('</script>',1)[0])
                        for row in data:
                            targets[target].update(('from='+row[2],'to='+row[3]))
                if target==root/'docs/Replays.html':
                    data=json.loads(target.read_text().split('id="data">',1)[1].split('</script>',1)[0])
                    lengths={r[0]:len(r[3]) for r in data['cases']}
                    pieces=parsed.fragment.split('/')
                    if len(pieces)==4 and all(0<int(pieces[i+1])<=lengths.get(pieces[i],0) for i in (0,2)):
                        targets[target].add(parsed.fragment)
                if parsed.fragment not in targets[target]:
                    raise ValueError(f'{dest.name}: missing fragment {ref}')
            count+=1
    print(f'{len(destinations)} reading guides, {count} local paths and links checked.')

if __name__=='__main__':
    validate([write_page(n) for n in range(len(pages))])
