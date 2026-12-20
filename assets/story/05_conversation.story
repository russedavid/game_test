# A contact knows only what someone actually told them. Fields below
# distinguish what the traveller has learnt from what the player suspects.
field passenger no no,yes | Driver described the man who got off early
field pickup no no,yes | Driver saw Falk come to meet that passenger
field saturday no no,yes | Asked Falk about the missed pickup
field lodging no no,yes | Asked about the price of a room
field lobby no no,yes | Asked Falk where to wait
field fares no no,yes | Waited while the driver balanced his till
field door_talk no no,yes | Falk told you whose bell he rang
field buttons no no,yes | Asked Falk about his button
field jacket no no,yes | Emil described a button like Falk's
field spoke_lodger no no,yes | Spoke to the clerk about Seidel's visits
field met_writer no no,yes | The reporter introduced herself
field meeting_talk no no,yes | Gerda described a meeting
field kin no no,yes | Marta told you whom she hopes to call
field pickup_line none none,man,exchange | Who kept the tape connected
field record_as none none,fault,number,caller,refused,query | What the operator is being asked to do
field placed no no,yes | Can place the man in the coat at the cinema
field window_reason none none,company,tape | What the woman at the window heard
field hospital no no,yes | Voss explained the hospital call
field counter_news no no,yes | Asked what the paper can do for someone looking for a person
field spare no no,yes | Emil offered to open the telescope for free

# No automatic identification from wandering up to the right actor.
# A deliberate appointment, an introduction or a matching description can
# identify a *tenant*. Proving the man's other name is a separate step.
event by_door visit=yes target=door cue!=none placed=no | placed=yes
event by_intro encounter=met placed=no | placed=yes
event by_button late_watch=yes jacket=yes placed=no | placed=yes
event by_description passenger=yes late_watch=yes placed=no | placed=yes
event likely_arrival passenger=yes namecheck=yes match=no | match=likely
event likely_coat passenger=yes late_watch=yes match=no | match=likely
event likely_errand pickup=yes followed=yes match=no | match=likely
event likely_room door_talk=yes flinch=yes match=no | match=likely

event likely_walk jacket=yes late_watch=yes match=no | match=likely
