# A breach of trust is independent of how much of the harm can still
# be prevented. The woman in red is not aware of a sealed letter until
# somebody tells her. Reaching a reporter cannot unpost the letter.
scene tell_list marta | At the kerb
text | "A list of numbers? With names on it?" You tell her yes. She puts the folded page in her pocket.
when promise=broken | "I asked you for one thing."
when press_hold=agreed | You tell her the reporter will ask the editor to leave the names off. "And how many people will have seen them by then?"
choice try_help repair_word | "I'll ask the reporter to ring ahead. The mail won't get there till after six."
  if press_hold=none fuse=in minute<106
  set repair_offer=yes marta=closed
choice face_it face_cost | "I'm sorry. I should have asked you first."
  set marta=closed
scene repair_word marta | A request
text | "Go now." She takes hold of your sleeve to stop you. "Wait. If they want a name, give them yours."
scene face_cost marta | At the kerb
text | "Yes. You should." She smooths the note against her coat. You leave her to it.

scene hold_names liese | At the post office
text | "You posted the carbon?" She looks at her watch. "If I get the desk at six I can catch them before they open that envelope. I can't ask them to ignore a story."
when repair_offer=yes | You hear again what the woman in red said about giving them your own name.
choice accountable line_drawn | "Use my name. I'll say where the list came from and how to check it."
  check talk
  bonus 25 reporter=ally
  bonus 18 repair_offer=yes
  bonus 18 driver_signed=yes
  bonus 15 gauge_note=yes
  bonus -18 reporter=refused
  time 1
  pass press_hold=agreed reporter=ally town+=1 frank=yes
  fail no_pull press_hold=refused
choice no_account no_pull | "I don't want to be in the paper myself."
  set press_hold=refused
scene line_drawn liese | On the record
text | "All right. I'll have them print your account of the wiring and leave the other names out." She hands you the pencil. "That's what I'm asking for in writing."
text | It takes you three tries to write your name legibly.
scene no_pull liese | The deadline
text | "I've got no proof besides that piece of paper. I'm not going to tell you I can protect anybody with that."
memo owned_list=yes | The carbon | I told the woman in red I sent the list. She had to ask me whether the names were on it.
memo press_hold=agreed | The paper | Liese will try to substitute my signed account. The envelope is still in the post.
memo press_hold=refused | The paper | I couldn't get a promise from the reporter. The original list is still going to the district editor.
memo disclosure_known=yes | The exchange | The fault book has a note about the cafe. I didn't give them a name.
coda fate=saved evidence=handed press_hold=agreed exit!=phone or fate=cost evidence=handed press_hold=agreed exit!=phone smoked=no | The district edition prints one name beneath the account of forty tapped lines. Yours. The editor keeps the envelope on file.
coda fate=saved evidence=handed press_hold!=agreed exit!=phone or fate=cost evidence=handed press_hold!=agreed exit!=phone or fate=cost evidence=handed smoked=yes | The following morning every name on the carbon appears in the paper. The woman at the cafe takes her copy home folded inside out.
coda fate=saved evidence=handed press_hold=agreed owned_list=yes or fate=cost evidence=handed press_hold=agreed owned_list=yes smoked=no | Marta sends you a cutting with a single line written in the margin. "That's better. I still wish you'd asked."
