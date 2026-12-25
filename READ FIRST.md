# Pokopia eVRlution 0.1.0 Full — Player guide

I run the **base game** on my Windows x64 PC through **Recompia 0.16.0**, using a **Meta Quest 3** with **Virtual Desktop**. Compatibility with other headsets, DLC and DLC updates is unconfirmed.

[Install](#install) · [Launchers](#launchers) · [Controls](#controls) · [Cards](#cards) · [Moves](#moves) · [Food and farming](#food-and-farming) · [Building and mic](#building-and-mic) · [Bag, map and camera](#bag-map-and-camera) · [Mixed reality](#mixed-reality) · [TV and arcade](#tv-and-arcade) · [Performance](#performance) · [Help and restore](#help-and-restore)

## Quick start

- **VR Options** — Click the right stick on the title screen or both sticks together during gameplay.
- **Evolved Mode** — Click the left stick for move cards or the right stick for inventory cards. Turn your palm toward you and swipe with your other hand.
- **Food** — Squeeze the right grip at your right hip, lift your hand and release.
- **Jump and Surf** — Press B to jump. At the Surf prompt, press B to start swimming.

## Install

1. Start your own copy of Pokémon Pokopia through Recompia in desktop mode and check that your save works. Close the game and back up your save. You’ll need an OpenXR headset. The installer checks for extracted game data ID `655360`.
2. Download **eVRlution-0.1.0-Full-Windows-x64.zip** from GitHub Releases. Extract the whole thing somewhere short like `C:\Games\eVRlution`. Keep Setup and the kit folder together. Allow about 2.5 GB of free space for extraction and installation. You don't need to build anything.
3. Double-click **Setup.exe**. Type **I**, hit Enter and pick the **pkp.exe** you normally use. If you have more than one, check the folder for the right save and `pkp.ini`. Point it at the game executable inside that folder.
4. Wait for **Ready**. It checks 6,215 files including the artwork. Give it a little time. Leave `eVRlution-backup` in the game folder. Keep the extracted installer so you can restore later.
5. Connect your headset to the PC and start your OpenXR runtime. If you're using Virtual Desktop, connect to the PC first. Use **VDXR** for hand tracking and mixed reality.
6. Open **Play eVRlution.bat** next to **pkp.exe**. Click the right stick, choose **Play Style → Evolved Mode**, press A, then B to back out. Continue your save.

The Full ZIP includes the original move-card faces and backs, hand models, food, backpack and Pokédex. Setup builds the inventory pictures from your game files. You unlock moves through normal gameplay.

## Launchers

Setup adds two launchers next to **pkp.exe**. Both use the same save. Save and quit before switching between VR and desktop play.

| Open this | What it does |
| --- | --- |
| Play eVRlution.bat | VR and mixed reality. Starts with a 1920 × 1920 render target and experimental GPU frame generation enabled. |
| Play-Flat.bat | Desktop play with VR off. Uses your usual controls.ini. |

To switch between **Evolved Mode**, **Normal First**, **Normal Third** and **Tabletop MR**, open **VR Options → Play Style**. Click the right stick at the title screen or both sticks during play, choose the mode and press A.

## Controls

These are Quest button names. Grip means the side squeeze. Trigger means the one under your index finger. Click means push the stick straight in.

| In Evolved Mode | Do this |
| --- | --- |
| Walk and turn | Left stick moves. Right stick turns. Head Steering changes what counts as forward. |
| Run | Move with empty hands and squeeze left grip. Standing still with a move out can change that hand instead. |
| Jump, Surf, back | B during play jumps where allowed. At the water prompt it starts Surf. In a menu B goes back. |
| Interact or confirm | A. Or point your free right controller, wait for the highlight and pull right trigger. |
| Pick up or inhale | Y. You can also teach it your inhale sound. |
| Stow | Reach behind your back with the holding hand or press X with Shoulder Bag on. X opens the regular bag with that option off. Camera X is selfie. |
| Strafe or use a move | Left trigger depends on what you're holding. Right trigger aims, interacts, casts or places. |
| Move cards or inventory | Short left or right stick click respectively. Click again to put the deck away. |
| Quick camera change | Hold the centered right stick click about a second, then release. Repeat to return. Changing areas can restore your chosen style. |
| Recenter | On the move card, hold REC for a second. Turn on Card Recenter in Comfort if needed. |
| VR screenshot | Hold the centered left stick click for about 0.7 seconds until the buzz, or F12. Look in `vr-screenshots` in the game folder. |

**VR Options** opens with just the right stick click at the title, both clicks together during gameplay. Use the left stick up and down. Highlight the heading and go left or right for another page. A selects, left and right adjust, B backs out. Center the stick between taps. Put down anything you're carrying before trying a different interaction.

**Normal First** keeps the view in first person with regular button moves and front-facing menus. **Normal Third** gives you the regular camera in VR. You can still see move effects in first person. Pick either normal mode if you don't want to reach for the bag or do the gestures.

**Xbox pad** in a normal mode — press a pad button or move its stick to take over. A confirms, B runs or backs out, X opens the bag, Y picks up, RB jumps with the defaults. Use both stick clicks for VR Options, then D-pad or left stick and A/B. Touch a Quest button to take control back.

### Hand controls and greetings

Squeeze grip to curl your middle, ring and pinky fingers. Pull trigger for your index. Touch and lift your thumb on a supported controller. The tint follows your character's skin setting. If a hand resists a wall, pull it back into open space. Check **Devices → Tracked Hands / Expressive Hands**.

At a Talk prompt, wave an open, empty hand side to side with grip and trigger released. Try a slow head scratch and a stroke along the body. Check **Feedback** for hearts, petting rumble and contact strength. To actually talk, point at them and use right trigger or press A near the prompt. Same idea for doors, benches and the Pokémon Center PC. Use the regular game menus for trades, cooking, crafting and the shop.

## Cards

**Left palm = moves.** Click left stick, turn the palm toward you, swipe sideways across the card with your right index finger, then lift your finger off before the next swipe. Let the new card settle. Keep it out while using the move. Click left stick again to put it away and go back to regular hands.

**Right palm = inventory.** Click right stick. The middle card is the equipped stack. The lifted, glowing card is the one you're about to choose. Reach to a side card with your left index, then squeeze left grip or trigger and release. You can see up to five at a time.

- Swipe **sideways across the center** with your left hand for more items. Swipe **up or down** for another populated category. Start over the card, cross it in one motion and lift away. Tiny circles on the card make it harder.
- Look at the **top** for the category and below the picture for the name and count. Look for Materials, Blocks, Seeds, Furniture, Decorations, Recipes and Key Items. Empty categories get skipped. Seeds can show the grown plant with a seed pouch. Some projects use a representative picture.
- Rest your fingertip on the **star** over the fan to pin or unpin the center stack. Swipe vertically to **Favorites**. You can pin up to eight items.
- Ordinary food lives in your right pocket. A queued **Spit Out** stack can still show a card. If the item is still in your hand after closing the deck, reach behind your back or use X.

## Moves

Get close enough for a valid target. Draw the move with the left deck. Squeeze either grip for that hand's tool, or do both. **Moves → Click Grip Tools** switches toggle and hold. Keep **Physical Moves** on for gestures. You can also use the trigger to activate a move.

| Move | What to do |
| --- | --- |
| Water Gun | Aim a hand at dry soil and pull its trigger. Try the other hand too. For the sound version keep this card out, close the item deck, exit building and look at the target. |
| Leafage | Bring out the vine and sweep it at a valid patch. |
| Cut | Grip to bring out the curved blades. Slash across something cuttable. |
| Rock Smash | Gloves up. Pull back and punch toward a breakable rock once the marker is on it. Small motions work. |
| Rototiller | Bring out both digging paws. Circle your arms together over workable soil. |
| Strength | Find something with a Grab prompt. Use the contextual Strength card, grip for the big arms, hold that trigger to grab and release to let go. |
| Headbutt | Wait for the tree's Headbutt prompt. Pull your head back slightly and nod forward. |
| Camouflage | Choose the Zorua card and use the move trigger. Your hands disappear during the transformation. |
| Magnet Rise | Pick the Magnemite card when learned. Use the move button and follow the game's rise controls. |
| Rollout | Select Graveler and activate Rollout. The default camera stays level. For a spinning first-person view, release left grip once rolling, then squeeze and hold it again. Release to return to the level view. |
| Surf | Walk into water until Surf is offered, then press B. Surf starts without a card. |
| Glide | Use the regular airborne Glide prompt once learned. Glide starts without a card. Your view sits ahead of the face so you can look down at your shadow. |

For a move without a hand tool, try holding right grip near your chest and flicking forward. **Moves → Target Marker** and **Interactions → Target Haptics** help you tell when you've lined it up. For swim position see **Comfort**, for Glide and Rollout see **Ride Cameras**.

## Food and farming

**Select food.** With a free right hand, squeeze at your right hip, lift about a hand's length and release. Swipe sideways over the food to switch. The little name and count show up while browsing. Fingers wrap around small food, dishes sit on your palm. Try a berry, soup, a salad or a smoothie.

**Eat, pass or throw it.** Bring it to your mouth and pull it back to see the bite. Bring the other hand close and grip to transfer it. Release grip during a short toss. Squeeze to catch. Hold it near a receptive Pokémon or toss it their way. A missed throw splatters on the ground. Check **Moves → Physical Food** and **Interactions → Two Hand Food**.

**Plant and pick.** Choose seeds, hold the hand over good soil for a moment or press A. Watch for the little seed drop. On a ripe crop or attached fruit, reach close with a free hand, squeeze and give it a little pull or hold for a beat. Wait for the pickup sound, tick or check. Stow behind you. Check the bag count before pulling again. If you open the food pocket while bending down, try picking with your left hand. Try Headbutt if a tree offers it.

## Building and mic

1. Choose a building stack from the cards or bag. Use the game's **Spit Out** action when offered. Wait until the placement preview is up.
2. Aim with the holding controller. The preview snaps to the grid. Green is good, red is blocked. Turn your wrist if Rotate is offered. Pull the trigger to place. Your stack count is on the card.
3. With **Spit to Build** on, make a short, sharp “ptoo” sound near the headset microphone. Pause between blocks. Building takes priority over Water Gun while the placement preview is active.
4. For **Water Gun**, put the build stack and right deck away. Draw Water Gun, aim your view and do the same sound. For **inhale**, stand near loose items and make a steady sucking sound. Y still works.

**Train the microphone to recognize your sounds**

- Make your headset mic the active Windows input. If you're streaming, turn on mic forwarding. Use **Moves → Breath Inhale** and **Spit Sounds → Spit Water Gun / Spit to Build** to pick what listens.
- Open VR Options, go up to the page name and go right past **Spit Sounds** to **Mic Training**. Choose **Record Spit**. Follow the two cues with a quiet gap. Do **Record Inhale** the same way.
- Use **Test Sounds** to see the meter and recognition messages without spending blocks. B cancels. **Reset Both Sounds** asks before clearing them. Training stores measurements locally. No audio upload is needed.
- Adjust Breath Sensitivity on **Moves**, Spit Sensitivity on **Spit Sounds** and Mic Status on **Feedback**. Lower sensitivity if talking fires a move. You can turn these off individually and stick to buttons.

## Bag, map and camera

**Backpack.** Reach behind your shoulder, squeeze grip and bring it forward. Release to float it. Reach into a slot or point and pull trigger. Grip the case to move it. Stow the bag behind you. If you prefer X for the normal bag, turn off Shoulder Bag on **Devices**.

**Pokédex.** Reach to your chest, grip and pull forward. On the home page the map and your marker are on the flip-up lid. Tap the lower screen for apps. Back is below the screen. Go home, then press B to see it fold shut. Let go to float it and grip again to move it. When a discovery or computer page opens, look across the page and use the normal menu controls.

**Change how you hold stuff.** Turn on **Devices → Saved Holds**. Under **Device Holds** choose Save Bag Hold, Save Dex Hold or Save Camera Hold. Draw it, float it and grip the case at the angle you want. Use the matching Reset if it feels weird.

**Take a real in-game picture.** Grab the little camera inside the backpack. Point the camera itself. Wait for the guide on the LCD and look for the subject name and album count. Right stick up/down zooms. X flips to selfie. Press A or either trigger once. Amber means busy. A green check means the album got a photo. B puts it away. The game handles the quest conditions, so check the subject and free album space.

**Headset screenshots.** Hold the left stick click or press F12 to save a screenshot. Use the album camera for in-game photo requests.

## Mixed reality

Start with the board, then set up the floor, furniture and any virtual screens you want to use.

### Setting up passthrough

1. Connect the headset with Virtual Desktop. Use VDXR for OpenXR. If you want bare hands, enable hand tracking on your headset and hand tracking passthrough in Virtual Desktop. Keep controllers handy for setup.
2. Open **Play eVRlution.bat**. At the title screen, click the right stick and select **Play Style → Tabletop MR**. Get into the world. Turn on **Tabletop MR → Passthrough Key**.
3. In Virtual Desktop on the headset, turn on VR passthrough and set the key color to **RGB 255, 0, 255**. That's the bright magenta. If the room is still pink, the game is drawing its key but the streamer hasn't removed it. Turn the key off in the mod for a dark surround. Turn streaming passthrough off again when you go back to regular VR.
4. Find **Recenter Table**. To put it somewhere specific hold your right controller where you want the center and press A on **At Right Hand**. Tweak Board Width, Zoom, Below Eyes and Distance if needed.

**Board controls.** Grab a blue handle with grip or pinch. Move your hand up, down or across the room. Grab a second point with the other hand to resize and turn the board. Release both to leave it there. Width changes the physical board, zoom changes how much of the world fits on it. Start with it low enough that you can look down into it. Move it around to see behind things. You can still play with the regular controls.

**Hands.** Put the controllers down, let the headset find your fingers and check **Companion** for Finger tracking active. The room view is supplied by your streamer. Real hand visibility over solid game pixels depends on the headset and streamer. If tracking drops, pick the controllers back up.

### Floor and furniture setup

- **Room → Use Headset Floor** starts with the headset's floor. If they're sinking or floating, use **Set Floor**. Lower your right hand to floor level and tap A or pinch once. Fine tune **Floor Lift (cm)**. Positive raises it.
- **Add Furniture** makes one flat rectangular support. Face the furniture. Mark one top corner, then the diagonally opposite corner on the same surface. **Two marks per rectangle**, A or right pinch for each. Turn the outline with the right stick if it's going the wrong way.
- Now you're in the preview. Hold right grip and move, or drag with a right pinch. Turn with right stick or a left pinch. **Press A again or do a quick right pinch to place.** B cancels. Use **Adjust Last** to fix the last one. **Undo Last** and **Clear Furniture** remove them.
- You get up to **12 surfaces**. Use a second rectangle for the other half of an L-shaped couch. Set one for the seat and one for a higher section if needed. The mod knows the surfaces you mark. It can't guess where every real object is. Tracking resets can clear room placement.

### Picking up Pokémon and setting them down

1. Turn on **Companion → Pick Up**. Point at a visible resident and **hold grip**, or touch them and **pinch and hold** with tracked fingers. Wait for the whole character to lift. If it says Keep holding, give it a moment. Try another angle or come closer if they're half hidden.
2. Carry them clear of the board and open your hand over the floor or a surface you marked. **Four at once, including your character.** For a palm buddy, keep them small, turn your other open palm up, release just above it and pet them gently with a free finger.
3. To go big, grab them, add the other hand and spread the two pinches apart. Bring them together to shrink. Release onto the floor. **Companion** has Swing, Size, Roam Radius and Follow in Room.
4. Return them by lowering them close over the board and releasing. Tap **B** to recall the held or targeted visitor, or the latest one if you aren't aiming at anybody. **Hold B** to return all. **Call Friends** brings floor friends toward you instead.
5. Try picking ripe fruit off the board with a free hand. Hold until it lifts and offer it by a room visitor's mouth. You can also give it a short toss for fetch. The actual game still decides whether they accept food.

**Room Play** controls how you interact with nearby Pokémon.

- **Whistle Recall** — turn this on, then give a short whistle near the headset mic. Or use Call Friends.
- **Hugs and Handshakes** — grow a friend to at least 0.70 m and put them on the floor. Face them with empty hands. Offer one open hand and hold it there, or spread both arms, wait for the response and bring them in for a hug. Let go to reset.
- **Dance Voice** — say “dance party” near the headset mic. It uses local English speech recognition. **Dance Party** on the menu works too. The dance lasts about 12 seconds.
- **Room Photo (5s)** — set up the shot and step back. It saves the game layer in `vr-screenshots`. The room you see through passthrough comes from the headset and won't be in the PC shot.

### Controlling Ditto on the floor

Pick up **your own character**, carry them off the board and set them down. The left stick moves them. A talks when another visitor is in range and jumps otherwise. You can jump onto the blocks you place.

| Floor building | What to press |
| --- | --- |
| Enter or leave build mode while standing on the floor or your blocks | X |
| Aim a spot in front of you | Right stick |
| Change between grass, sand, stone, wood and brick | Y |
| Spit a block | Right trigger or a recognized spit sound with Spit to Build on |
| Take back the last block | Left trigger |
| Jump onto the next step | A |

You can stack up to 12 high with 128 room blocks total. Give yourself room to land. Room blocks stay separate from permanent builds and inventory in your save.

## TV and arcade

Align a virtual screen with a TV or arcade cabinet in passthrough. The physical display can stay off.

1. In Tabletop MR leave **Pick Up** and **Passthrough Key** on. Open **TV Screens → Add TV or Arcade**. Face it square on.
2. Mark **top left**, then **top right**, then **a point on the bottom edge**. Use your right hand with A or a pinch to mark each. Use a landscape screen. No need to touch the glass.
3. Hold **right grip** to move it. Use **right stick sideways to turn, up/down to tilt** for the slant of an arcade. **Left stick up/down** changes size. **X** cycles Flat, CRT and Inward. With hands, right pinch drags, left pinch turns and tilts, two pinches resize.
4. **A** or a quick right pinch confirms. **B** cancels. The outline disappears after you set it up. **Adjust Last Screen** lets you fix the last one. Remove Last Screen and Clear Screens are there too. You can mark four.
5. Pick up your player and give them a little toss toward the screen. Keep the controller in your hand throughout the motion. The screen powers up with your current game in flat view. Play normally. No need to launch a second game.
6. Point at the screen, pinch or grip and pull your player out. Put them back over the board. You can also **click both sticks** while playing on a screen to return to the board.

## Performance

Open **VR Options → Performance** to adjust the headset image. Change one setting at a time.

- **Play eVRlution.bat** uses shader prewarming. Give new areas a moment to settle.
- Under **Performance**, try **Fixed Foveation** on hardware that supports it. It reduces peripheral shading. **Sharpness** adjusts the headset image. Start modest and look at lettering.
- **GPU Frame Gen** starts on. If hands or menus smear during quick turns, switch it off here. Keep streaming spacewarp off while GPU Frame Gen is active.
- For **72Hz Spacewarp**, turn off GPU Frame Gen first. Set the headset to 72 Hz, enable spacewarp in the streamer and turn on 72Hz Spacewarp in Performance. Generated frames do not count toward native frame rate.
- For comfort adjust Eye Height, HUD Size, Floating HUD, Head Steering, Turn Speed and ride offsets. **VR Shortcuts** controls the screenshot and view shortcuts. When a menu pops up, let the sticks center first.

## Help and restore

| If this happens | Try this |
| --- | --- |
| Setup can't find the game | Pick the folder's actual pkp.exe. Check it has pkp.ini and pkp_rt.dll. Make sure the game works flat first. |
| Card artwork mismatch | This builder checks the 655360 data before swapping files. Check the romfs path in the fs section of pkp.ini. Keep the game files local. |
| Only a monitor picture | Connect the headset first, check the active OpenXR runtime, close the game and reopen Play eVRlution.bat. |
| No cards or physical devices | Select Evolved Mode. Check Move Cards, Pocket Pokédex and Shoulder Bag on Devices and Held Items on Interactions. Tap the sticks instead of holding them. |
| A card swipes twice or menus jump | Slow down, lift clear between swipes and let the stick return to center between steps. |
| No move, harvest or photo credit | Check the move is learned, the right card is out and there's a valid target. For photos look for a subject name and a green check. |
| No sound response | Try Mic Training → Test Sounds, check the headset input and lower background noise. Turn off individual listening features when you don't want them. |
| Can't pick somebody up | Exit room setup. Open your hand completely and start a fresh pinch near a visible character. Check Pick Up and the four visitor limit. Hold B to clear the room. |
| Still in an old play style | Open VR Options → Play Style and select the mode you want. A long right stick press only changes the current view temporarily. |

**If you installed an earlier build** use its original Setup.exe to restore first. The Full installer already includes the art. You don’t need to merge files or copy another ZIP over it.

**To remove or update** close the game, open this version's **Setup.exe**, type **R**, hit Enter and choose the same pkp.exe. It puts your previous runtime, loader, VR assets and matching launcher files back. Your replaced mod files go in an `eVRlution-retired-…` folder. Restore leaves your saves and any settings the game wrote alone. After restoring you can install a newer release. Keep your backup until you're happy.

**Reporting an issue.** Hold the left stick click to take a screenshot. Include your launcher, headset, play style and steps to reproduce the problem. For logs, look for `evr-*.log` next to the game and remove personal paths before sharing relevant lines. Keep game files, keys, saves and microphone profiles off GitHub.
