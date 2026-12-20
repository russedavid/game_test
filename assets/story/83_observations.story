# A page seen while conscious. Reading it twice never awards a second
# benefit, moves a person or advances the clock. In particular an
# answered call in a gap does not give the player a name or a transcript.
learn news always | saw_bill heard_test
learn kino always | test_time
learn kino_unlatched always | test_time
learn cabinet wire=bridged | notice_314 number
learn cabinet always | site_314
learn cabinet wire=private | live_cut
learn accepted always | knows_door number
learn name_call record_as=number | knows_door number
learn no_name always | knows_door number
learn extension always | knows_door number
learn borrowed always | heard_secret
learn signal always | site_314
learn other_plug always | heard_test tap_known
learn news_desk always | heard_test
learn below_patch always | heard_test
learn dark_house always | seen_wings
learn work_light always | seen_wings
learn stairs keyring=rail | seats_known
learn usher always | seats_known
learn step_lights always | seats_known
learn over_again always | seats_known heard_deadline copy_hint
learn span always | heard_deadline copy_hint
learn masked always | seal_known
learn work_order always | live_cut heard_deadline second_known knows_cut copy_hint seal_known
learn channel always | live_cut
learn playback always | heard_test
learn cans always | second_known read_route copy_hint
learn dispatch always | read_route second_known learned_recall dispatch_warning heard_deadline
learn dispatch copy=bench spool!=severed | recall_test
learn bit always | birthmark
learn work_order always | heard_test
learn prior_hold always | read_route
learn wax_hand always | special_code
learn motor always | knows_cut
learn motor seal=open | seal_known
learn motor wire!=private | live_cut
learn last_frame fate=pending | copy_hint
learn instructions_wire always | live_cut
learn pulse_wire always | heard_test live_cut
learn waybill always | read_route second_known
learn freight always | read_route
learn restore_voice always | knows_archive
learn ask_franz always | second_known copy_hint
learn man_back always | copy_hint
learn clock_motor always | seal_known live_cut knows_cut
learn reel_lamp always | seats_known
learn where_franz always | heard_test test_time
learn her_log always | knows_gap
learn seen_minutes always | knows_gap
learn seen_marks always | mark_seen
learn scratches always | mark_seen
learn shut_up always | mark_seen
learn deliberate always | mark_seen

# The private notebook describes what the traveller can know. The first
# matching reflection refines the immediate impression without reciting
# any of the choices taken without his knowledge.
reflect impression=listener mark_seen=yes | Three little pits in the glass. One hook in my glove. I can still feel the others.
reflect impression=listener gap_source=listener time_asked=no | I remember the pain. Then I was out on the pavement. How long did I stay on that call?
reflect impression=listener covered_by=driver | I'll have to wash the driver's handkerchief. I keep thinking about that. It's easier than thinking about the phone.
reflect impression=listener told_board=yes gap_source!=listener | Someone at the exchange knows. I won't have to pick it up again to tell them.
reflect impression=optic lens_contact=yes | When I described the star to him he went very quiet.
reflect impression=knife wound=cut | I'm bleeding inside my coat. The clerk at the hotel might have a bandage.
reflect impression=hands curtain=drawn | The curtain stopped it. Under the hem there's a groove in the boards as wide as my shoe.
reflect impression=shunt braid=quiet | The ordinary calls are back. For the first minute we just sat there and listened.
reflect impression=splice spool=severed | I keep hearing those three clicks, even with the wheel stopped.
learn box_office always | knows_door test_time heard_test
learn protect always | live_cut site_314
learn private_line always | site_314
learn cut_listener always | live_cut
learn borrowed always | heard_cafe
learn detached always | seal_known
learn name_lens always | knows_door
learn pencilled always | optics
learn glass_house always | glass_scale
learn same_print always | second_known copy_hint
learn franz held_film=yes | second_known copy_hint
learn safe_franz always | heard_test
learn clock_key always | knows_door
learn hem always | twin_dark
pocket counterstub=held corner_cut=no | A cloakroom check from the Kino. 084.
pocket counterstub=held corner_cut=yes | Check 084. One corner torn off.
reflect impression=hands twin_dark=yes twin_test=yes | In the light they moved together. In the dark I could move just one. Could it work on two prints of the same film?
reflect impression=usher method=stub | One ticket in its hand, the other on the floor. A hole went through both.
learn pulse_wire always | knows_door
learn restore_voice always | knows_door
learn wax_wire always | knows_door
learn call_ahead always | relay_said
learn instructions_wire always | site_314
learn ordinary_calls always | live_cut
learn name_on_file always | warned_boy heard_deadline
learn first_line always | heard_deadline
learn purpose always | reason_seen
learn tenant encounter=identified | placed
learn appointment_ear always | knows_door
learn appointment_lost always | knows_door
learn careful_meeting always | heard_test
learn time_felt gap_source=listener or gap_source=cabinet | knows_gap
learn wire_driver always | met_driver
learn clean_hanky always | met_driver
learn count always | met_driver
learn seen_minutes covered_by=driver | met_driver
learn after_hours always | green_cross
learn ear_doctor always | green_cross
learn bandages always | green_cross
learn dispensary always | green_cross
