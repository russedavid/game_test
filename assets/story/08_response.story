# Present knowledge. A witness keeps the last local disturbance they
# perceived. A reply acknowledges the interruption. Nothing below records
# a hidden sentence, a selected response index or a list of past choices.
field impression none none,noise,listener,guest,stag,optic,paper,swarm,hands,usher,splice,shunt,underside,drift,world,cabinet,ridge,grip,rescue,knife,fuse,breakin,voices,filmcut,forced,release,photographs,antlers | Last event the traveller remembers
field gap_source none @impression | Place of the last missing interval
field gap_start 0 0..108 | Minute at the last clear memory
field gap_length 0 0..108 | Unaccounted minutes on waking
field last_loss 0 0..99 | Last immediate shock, before any missing time
field booth_id -1 -1..9999 | Position of the damaged public telephone
field letter_id -1 -1..9999 | Position of the damaged letter flap
field ear sound sound,bleeding,bound,sore | Small cut behind the ear
field splinter none none,caught,kept,desk,exchange,shown | Filament taken from the receiver
field call_end none none,dropped,hooked,called,live,warned | State of the receiver
field phone_warning none none,asked,posted,reported | Warning or report about the damaged booth
field phone_help none none,shout,offered,accepted,refused,alone | Help by the telephone
field first_hand none none,driver,porter,marta,emil,liese,watcher,tenant,locals | Person who came up to the booth
field public_report none none,marks,unwell,warned | Account given in public
field carried_word none none,onway,desk | Warning carried from Markt to reception
field word_delay 0 0..5 | Minutes until the hotel gets word
timer word_delay
field told_desk no no,yes | Told the hotel about the damaged booth
field told_board no no,yes | Made a report of an injury to the exchange
field told_liese no no,yes | Told the reporter about the receiver
field voice_consent none none,asked,yes,no | Marta's instructions about the recording
field falk_told no no,yes | Mentioned the dialled number to Falk
field man_heard no no,yes | Challenged the caller about the telephone
field phone_trace no no,yes | Looked at the damage after the call
field booth_fault no no,yes | Physical fault observed at the telephone
field alarmed no no,yes | Alarm raised at a public encounter
field crossed no no,yes | Learnt about the cross connection
field testimony none none,driver,liese,marta,emil,clerk,operator,franz | A person willing to confirm what they saw
field test_time no no,yes | Knows about the scheduled cinema test
field heard_deadline no no,yes | Explicit warning about the outside connection
field second_known no no,yes | Knows of the second print
field seats_known no no,yes | Saw the key in the front row
field operator_safe no no,yes | Helped the operator escape the cords
field clerk_mirror no no,yes | Helga has responded to the mirror
field seal_known no no,yes | Understands the return light
field seen_wings no no,yes | Witnessed the swarm at close quarters
field warning_given no no,yes | Warned somebody else about the glass
field tremor no no,yes | Physical aftershock remains
field time_asked no no,yes | Asked another person to account for the time
field falk_saw no no,yes | Falk saw the broken pane at Markt
field note_at_booth no no,yes | Warning fixed to the glass by the player
field saw_driver none @impression | driver / last direct observation
field pending_driver no no,yes | driver / needs to respond
field saw_porter none @impression | porter / last direct observation
field pending_porter no no,yes | porter / needs to respond
field saw_marta none @impression | marta / last direct observation
field pending_marta no no,yes | marta / needs to respond
field saw_emil none @impression | emil / last direct observation
field pending_emil no no,yes | emil / needs to respond
field saw_liese none @impression | liese / last direct observation
field pending_liese no no,yes | liese / needs to respond
field saw_watcher none @impression | watcher / last direct observation
field pending_watcher no no,yes | watcher / needs to respond
field saw_tenant none @impression | tenant / last direct observation
field pending_tenant no no,yes | tenant / needs to respond
field saw_bell none @impression | bell / last direct observation
field pending_bell no no,yes | bell / needs to respond
field saw_franz none @impression | franz / last direct observation
field pending_franz no no,yes | franz / needs to respond
field saw_housekeeper none @impression | housekeeper / last direct observation
field pending_housekeeper no no,yes | housekeeper / needs to respond
field saw_switchwoman none @impression | switchwoman / last direct observation
field pending_switchwoman no no,yes | switchwoman / needs to respond
field saw_courier none @impression | courier / last direct observation
field pending_courier no no,yes | courier / needs to respond
# Anonymous walkers keep separate memories. The actor slot is stable across
# repeated visits in this street layout. No anonymous speaker inherits another's line.
field local_0 none @impression | Pavement witness 0
field local_1 none @impression | Pavement witness 1
field local_2 none @impression | Pavement witness 2
field local_3 none @impression | Pavement witness 3
field local_4 none @impression | Pavement witness 4
field local_5 none @impression | Pavement witness 5
field local_6 none @impression | Pavement witness 6
field local_7 none @impression | Pavement witness 7
field local_8 none @impression | Pavement witness 8
field local_9 none @impression | Pavement witness 9
field local_10 none @impression | Pavement witness 10
field local_11 none @impression | Pavement witness 11
field local_12 none @impression | Pavement witness 12
field local_13 none @impression | Pavement witness 13
field local_14 none @impression | Pavement witness 14
field local_15 none @impression | Pavement witness 15
field local_16 none @impression | Pavement witness 16
field local_17 none @impression | Pavement witness 17
field local_18 none @impression | Pavement witness 18
field local_19 none @impression | Pavement witness 19
field local_20 none @impression | Pavement witness 20
field local_21 none @impression | Pavement witness 21
field local_22 none @impression | Pavement witness 22
field local_23 none @impression | Pavement witness 23
field local_24 none @impression | Pavement witness 24
event carry_warning carried_word=onway word_delay=0 | carried_word=desk voice_notice=yes
field last_line none none,booth,test,clock | Which instrument the traveller used
field voice_notice no no,yes | Told the operator about a connection at the public phone
field withheld no no,yes | Kept the recording private
field scratched no no,yes | Noticed matching marks on the glass
field tap_known no no,yes | Heard that the test pair can feed the cinema
field voice_source no no,yes | Knows whose voice is on the tape
field lens_contact no no,yes | Told the old man what moved
field covered_by none none,driver,clerk,marta,liese,own | Cloth over the cut
field frank no no,yes | Accepted a public account of what happened
field last_claim no no,yes | Someone already tried to report this fault
field alerted_exchange no no,yes | Identified the source of the recording for the operator

# The time of the demonstration, what a particular prop does and the
# route of the parcel are discoveries, independent of the master clock.
field saw_bill no no,yes | Cinema entry and day of reopening on the front page
field heard_test no no,yes | Someone described the cinema's test
field read_route no no,yes | Dispatch collection times and destination
field knows_gap no no,yes | Someone can account for part of the interval
field live_cut no no,yes | Learned how to break the feed
field copy_hint no no,yes | Has a reason to look for a spare
field knows_cut no no,yes | Knows about the three white splices
field notice_314 no no,yes | Saw the street cabinet's label
field site_314 no no,yes | Knows where the test phone is
field knows_archive no no,yes | Learned where the records are kept
field speaks_clock first first,now,later | What the caller heard on 119
field mark_seen no no,yes | Close examination of the broken glass
field glass_scale no no,yes | Something crossed from a copy to the street
field signed_stop no no,yes | A request to hold the parcel has been lodged
field street_warning no no,yes | A witness has marked the unsafe stretch of road
field driver_signed no no,yes | The driver signed a statement about the knife
field frightened no no,yes | Disclosed a fear to another human being
field heard_cafe no no,yes | Heard cutlery on a recording

# A friend can offer to follow. Intervening still requires actual sight
# of the weapon. The two facts remain distinct in the desk and the game.
field escort none none,marta,liese | Following at a distance on the pavement
field guard_who none none,driver,marta,emil,liese,locals | Person in position to call Falk off
field bar_fight no no,yes | Asked the witness about Falk
field tended no no,yes | A witness helped with the knife wound
field warned_hotel no no,yes | A handkerchief was returned to Dieter
event stand_down escort!=none fight!=none | escort=none

# Two numbered scraps are the player's small, safe test of the same
# physical property as the reels. A matching half can divert the usher.
field counterstub none none,held,given,left | One of the paired cloakroom checks
field twin_test no no,yes | Experimented with duplicates in the footlights
field corner_cut no no,yes | Removed the corner of one paired check
field reached_out no no,yes | Called for someone to help in the auditorium
field birthmark no no,yes | The gate made the same three marks
field thumb whole whole,raw,wrapped | Thumb caught at the braid
field method none none,slip,spoon,paper,moth,stub | What the usher got
field late_lights no no,yes | Turned on the work lights after the swarm
field twin_dark no no,yes | Verified the checks separate in shadow

# Physical chain of custody. A cancelled booking still needs someone to
# deliver the cancellation. Warning the police does not move a film tin.
field withdrawal none none,signed,filed | The sender's written cancellation
field special_code no no,yes | Recognised consignment K84
field flap_seal none none,held,shown,left | Broken wax and part of a duplicate wrapper
field two_weights no no,yes | Saw the parcel change weight on the scales
field post_inspection no no,yes | A postal employee stopped the district dispatch
field learned_recall no no,yes | Read the instructions for emergency rewind
field recall_test no no,yes | Wound the shipping leader by hand
field registered no no,yes | Left the matching number in the box
field relayed no no,yes | Told the operator about the consignment
field dispatch_warning no no,yes | Knows the danger to the originals
field damage_paid no no,yes | Accepted liability for breaking the van lock

field bleed_for 0 0..12 | Minutes before the cut stops bleeding
timer bleed_for
event closing_cut ear=bleeding bleed_for=0 | ear=sore
field relay_said no no,yes | Asked the operator what happens to the first call
field local_report no no,yes | Operator can issue a public warning

field expected_by none none,bells,direct,exchange,receiver,test | How the tenant came to be waiting
field memory_note no no,yes | Found a written appointment after a gap
field heard_release no no,yes | Heard the man's question about letting go
field ear_confronted no no,yes | Challenged the tenant about the injury
field marks_given none none,truth,lie,kept | What the man learnt about the glass
field ruler no no,yes | Witness to the three-pronged gauge
field gauge_note no no,yes | Gave Liese a description of the gauge
field warned_boy no no,yes | Understands the risk to the first caller
field reason_seen no no,yes | The tenant described his aim
field taken_pulse no no,yes | Asked whether the man felt it too
field alone_gap no no,yes | Addressed the tenant's missing interval
field invited_grip no no,yes | Allowed the tenant near a bare hand

field track_x 0 -9700..9700 | Stag tracks, X in centimetres
field track_z 0 -9700..9700 | Stag tracks, Z in centimetres
field track_angle 0 -315..315 | Heading of the antlers, hundredths of a radian
field sheltered none none,bus,hotel | People have a place to go inside
field town_notice no no,yes | Operator announced a warning on 119
field dark_kind no no,yes | Someone was offered company in the dark
field hushed_friend no no,yes | Accepted the note from the woman in red
field said_goodbye no no,yes | Agreed to carry a note for the woman in red
field signed_warning no no,yes | Went on record with the reporter about the rising snow
field sky_button no no,yes | Put a lamp in the hotel window
field keep_ridge no no,yes | Promised to stay near the rail
# Loss of speech takes precedence over every earlier spoken greeting.
greet marta silent_marta copy=drowned originals!=home minute>=108 hushed_friend=no
greet marta waiting_marta copy=drowned originals!=home minute>=108 hushed_friend=yes

# Real street counters, each tied to its own sign in town.txt.
field coffee_hot no no,yes | Drank coffee at the serving window
field cafe_story no no,yes | Heard the waiter's account of the recording
field place_setting none none,hidden,kept,pinned | What became of a carbon left at the cafe
field green_cross no no,yes | Saw the hours at the pharmacy
field tested_wire no no,yes | Put the hook under the pharmacist's glass
field room_cloth no no,yes | Accepted a dressing at the night window
field development none none,waiting,ready,kept,used | Second set of photographic prints
field develop_for 0 0..6 | Minutes left on the photo ticket
timer develop_for
field custody none none,police,editor | Where Liese sent the evidence
field radio_band street street,cinema,clock | Selector on the outside demonstration set
field radio_sample no no,yes | Read a label on the test line
field radio_warning no no,yes | Played the operator's warning to the street
field met_driver no no,yes | Knows the driver's first name
event print_ready development=waiting develop_for=0 | development=ready
field rubbing no no,kept,compared | Three pencil marks on the ticket
field second_accident no no,yes | Compared the old sketch and today's spacing

# The contents of a sealed envelope cannot be recalled by publishing a
# different story. Record the delivery, the offer to intervene, and any
# prior recognition of an act that could have occurred in missing time.
field press_hold none none,requested,agreed,refused | The reporter's answer about withholding names
field owned_call no no,yes | Remembers asking the operator to identify a recorded caller
field disclosure_known no no,yes | Told by the exchange about a request made while unaware
field owned_list no no,yes | Admitted sending the carbon to the woman in red
field repair_offer no no,yes | Offered to speak to the editor for her
event public_copy evidence=handed record!=named | record=named
event past_the_press evidence=handed promise=private or originals=given promise=private or wire=public promise=private or leak=yes promise=private | promise=broken
event introduced_board bureau=yes operator=new | operator=met
