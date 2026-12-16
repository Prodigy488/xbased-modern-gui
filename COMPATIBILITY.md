# Compatibility

![summary](docs/media/compat-summary.svg)

**[Search this list as a web page](https://prodigy488.github.io/xbased-modern-gui/compatibility.html)** (filter by name, result or format).

## How it was tested

- **739 games**, in the three forms xbased reads from a games folder: **CCI** (compressed XISO, 536), **XISO** (`.iso`, 12), and **XBE** (an extracted game folder with a `default.xbe`, 191; xbased builds an XISO image of the folder first, and the test boots that).
- Every game was started from cold, left for about 30 seconds, and given a few Enter / Space presses to get past title screens. A screenshot, the log and the exit status were kept.
- Versions: CCI and XISO on xbased 1.3.6.17; XBE folders on 1.3.6.19 (the only change between them is that autofix no longer restarts a game that is installing).
- **This is a smoke test, not a playthrough.** "Boots and runs" means the game started, drew frames and was still running after 30 seconds. It does not mean the game is bug-free or that it plays well from start to finish. A black screen may be a long load, or something that needs more button presses than the test gave it.

## Key

| | Status | Meaning |
|---|---|---|
| 🟢 | Boots and runs | Running, with a picture, at 30 seconds (643) |
| 🟡 | Black screen at 30 s | Running but the picture was black; could be a long load or a real problem (37) |
| 🟠 | Exited / relaunched | The process ended on its own. Many are a game starting a second program (an installer, a launcher), which is normal; others need a look (46) |
| 🔴 | Crashes | The emulator stopped with an access violation (13) |

FPS is the average of the last readings; 60 is NTSC games, 50 is PAL games, 30 is a game that runs at 30 on a real Xbox.

## Games that need attention

| Game | Format | Status | FPS |
|---|---|---|---|
| 007™: NightFire™ | CCI | 🟠 Exited / relaunched | 60 |
| Agent Under Fire ™ | CCI | 🟠 Exited / relaunched | 27 |
| America’s Army:RoaS | CCI | 🔴 Crashes | 50 |
| Black | XISO | 🟡 Black screen at 30 s | 50 |
| Blitz: The League | CCI | 🟡 Black screen at 30 s | 39 |
| BloodRayne 2 | CCI | 🟡 Black screen at 30 s | 40 |
| BPS Trophy Bass 2007 | CCI | 🟠 Exited / relaunched | 50 |
| Burger King: Sneak King | CCI | 🟡 Black screen at 30 s | 50 |
| Capcom Classics Collection | CCI | 🟠 Exited / relaunched | 50 |
| Capcom Classics Vol. 2 | CCI | 🟠 Exited / relaunched | 60 |
| Castlevania CoD | CCI | 🟡 Black screen at 30 s | 60 |
| Chicago Enforcer | CCI | 🟠 Exited / relaunched | 60 |
| Conflict: Desert Storm | CCI | 🟡 Black screen at 30 s | 60 |
| Crash Tag Team Racing | CCI | 🟡 Black screen at 30 s | 50 |
| CRAZY TAXI 3 High Roller | CCI | 🟡 Black screen at 30 s | 60 |
| Dai Senryaku VII | CCI | 🟡 Black screen at 30 s | 60 |
| Dave Mirra Freestyle BMX 2 | CCI | 🟠 Exited / relaunched | 50 |
| Dead or Alive 3 | CCI | 🟡 Black screen at 30 s | 50 |
| DEAD OR ALIVE ULTIMATE | CCI | 🟠 Exited / relaunched | 60 |
| DEAD OR ALIVE ULTIMATE | CCI | 🟠 Exited / relaunched | 60 |
| Dead or Alive XtremeBeachVolleyBall | CCI | 🟡 Black screen at 30 s | 50 |
| DiabloX | XBE folder | 🟠 Exited / relaunched | 60 |
| Doom Legacy | XBE folder | 🔴 Crashes | 60 |
| Ed, Edd n Eddy: The MIS-EDventures | CCI | 🟠 Exited / relaunched | 60 |
| Fable | CCI | 🟡 Black screen at 30 s | 49 |
| Finding Nemo | CCI | 🔴 Crashes | 60 |
| Ford Racing 3 | CCI | 🟡 Black screen at 30 s | 49 |
| Furious Karting | CCI | 🟠 Exited / relaunched | 50 |
| Gauntlet: Seven Sorrows | CCI | 🟡 Black screen at 30 s | 50 |
| GTA San Andreas | CCI | 🟡 Black screen at 30 s | 38 |
| GUNGRIFFON Allied Strike | CCI | 🟠 Exited / relaunched | 50 |
| GUNVALKYRIE | CCI | 🟡 Black screen at 30 s | 60 |
| Half-LifeX | XBE folder | 🟠 Exited / relaunched | 60 |
| Halo 2 Multiplayer Map Pack | CCI | 🟠 Exited / relaunched | 60 |
| He-Man: Defender of Grayskull | XISO | 🟡 Black screen at 30 s | 40 |
| Hitman Contracts | CCI | 🟡 Black screen at 30 s | 60 |
| Hitman2: Silent Assassin | CCI | 🔴 Crashes | 60 |
| Indiana Jones | CCI | 🟡 Black screen at 30 s | 53 |
| James Bond 007: Everything or Nothing | CCI | 🟡 Black screen at 30 s | 40 |
| kill.switch | CCI | 🟡 Black screen at 30 s | 40 |
| KOF MAXIMUM IMPACT MANIAX | CCI | 🟡 Black screen at 30 s | 40 |
| Land of the Dead | CCI | 🔴 Crashes | 50 |
| MechAssault2 | CCI | 🟠 Exited / relaunched | 60 |
| Midway Arcade Treasures 3 | CCI | 🔴 Crashes | 50 |
| Myst IV Revelation | CCI | 🟡 Black screen at 30 s | 50 |
| Need For Speed - Underground 2 (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| New Legends | CCI | 🟠 Exited / relaunched | 50 |
| NHL Hitz 2002 | CCI | 🟡 Black screen at 30 s | 60 |
| Out of This World X | XBE folder | 🟡 Black screen at 30 s | 12 |
| OUTLAW GOLF | CCI | 🟡 Black screen at 30 s | 60 |
| Outrun 2006 - Coast 2 Coast (GLO) | XBE folder | 🟠 Exited / relaunched | 60 |
| Pac-Man World 3 (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| Prince of Persia WW | CCI | 🟡 Black screen at 30 s | 60 |
| Project Gotham Racing | CCI | 🟡 Black screen at 30 s | 50 |
| Project Gotham Racing | CCI | 🟡 Black screen at 30 s | 50 |
| Project Gotham Racing | XBE folder | 🔴 Crashes | 60 |
| Pulse Racer | CCI | 🔴 Crashes | 60 |
| Quake II | XBE folder | 🟠 Exited / relaunched | 60 |
| Quake III Arena | XBE folder | 🔴 Crashes | 55 |
| Rainbow Six - Critical Hour | XBE folder | 🔴 Crashes | 40 |
| Rainbow Six - Lockdown | XBE folder | 🔴 Crashes | 49 |
| Rayman 3 - Hoodlum Havoc (USA-JPN) | XBE folder | 🟠 Exited / relaunched | 60 |
| Robotech - Battlecry (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| Rollercoaster Tycoon | CCI | 🟠 Exited / relaunched | 50 |
| Rugby 06 (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| Scarface | CCI | 🟡 Black screen at 30 s | 50 |
| Scooby-Doo!™ Mystery Mayhem | CCI | 🔴 Crashes | 60 |
| Second Sight | CCI | 🟠 Exited / relaunched | 60 |
| Serious Sam | CCI | 🔴 Crashes | 60 |
| Shrek 2 (USA-JPN) | XBE folder | 🟠 Exited / relaunched | 60 |
| Silent Hill 4 - The Room (USA-JPN) | XBE folder | 🟠 Exited / relaunched | 59 |
| Sniper Elite (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| Sonic CD | XBE folder | 🟠 Exited / relaunched | 60 |
| Sonic Mega Collection Plus (GLO) | XBE folder | 🟠 Exited / relaunched | 56 |
| Spawn - Armageddon (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| Speed Kings (USA) | XBE folder | 🟠 Exited / relaunched | 59 |
| Sphinx And The Cursed Mummy (USA-JPN) | XBE folder | 🟠 Exited / relaunched | 60 |
| Splinter Cell - Chaos Theory | XBE folder | 🟠 Exited / relaunched | 60 |
| Splinter Cell - Pandora Tomarrow | XBE folder | 🟠 Exited / relaunched | 46 |
| Star Wars Episode III | XBE folder | 🟠 Exited / relaunched | 50 |
| Street Fighter Anniversary Collection | XBE folder | 🟠 Exited / relaunched | 40 |
| Tak - The Great Juju Challenge | XBE folder | 🟡 Black screen at 30 s | 40 |
| Test Drive - Eve of Destruction | XBE folder | 🟠 Exited / relaunched | 40 |
| Tetris World | XBE folder | 🟠 Exited / relaunched | 49 |
| The Godfather | XBE folder | 🟡 Black screen at 30 s | 50 |
| The Nightmare Before Christmas | XBE folder | 🟡 Black screen at 30 s | 50 |
| The Sims 2 | XBE folder | 🟠 Exited / relaunched | 36 |
| The Warriors | XBE folder | 🟡 Black screen at 30 s | 36 |
| Tomb Raider: Legend | CCI | 🟡 Black screen at 30 s | 50 |
| Top Spin | XBE folder | 🟠 Exited / relaunched | 60 |
| Transworld Snowboarding | XBE folder | 🟠 Exited / relaunched | 46 |
| Trivial Pursuit Unhinged | XBE folder | 🟡 Black screen at 30 s | 40 |
| True Crime - New York City | XBE folder | 🟡 Black screen at 30 s | 46 |
| Voodoo Vince | XBE folder | 🟠 Exited / relaunched | 50 |
| Wolfenstein 3D | XBE folder | 🟠 Exited / relaunched | 59 |
| Xbox Live Arcade | XBE folder | 🟠 Exited / relaunched | 40 |

## Every game tested

<details><summary>All 739 games (click to open)</summary>

| Game | Format | Status | FPS |
|---|---|---|---|
| #SILENT HILL: EXOTICA | XBE folder | 🟢 Boots and runs | 56 |
| #SILENT HILL: EXOTICA | XBE folder | 🟢 Boots and runs | 50 |
| 007™: NightFire™ | CCI | 🟠 Exited / relaunched | 60 |
| 187 Ride or Die | CCI | 🟢 Boots and runs | 50 |
| 2006 FIFA World Cup | CCI | 🟢 Boots and runs | 60 |
| 25 To Life | CCI | 🟢 Boots and runs | 37 |
| 4X4 EVO 2 | CCI | 🟢 Boots and runs | 1644 |
| 50 Cent: Bulletproof | CCI | 🟢 Boots and runs | 58 |
| Advent Rising | CCI | 🟢 Boots and runs | 43 |
| Aeon Flux | CCI | 🟢 Boots and runs | 34 |
| Agent Under Fire ™ | CCI | 🟠 Exited / relaunched | 27 |
| Aggressive Inline | CCI | 🟢 Boots and runs | 40 |
| Airforce Delta Storm | CCI | 🟢 Boots and runs | 55 |
| ALIAS | CCI | 🟢 Boots and runs | 50 |
| Aliens vs. Predator Gold | XBE folder | 🟢 Boots and runs | 60 |
| All-Star Baseball &#x27;03 | CCI | 🟢 Boots and runs | 40 |
| All-Star Baseball &#x27;04 | CCI | 🟢 Boots and runs | 40 |
| All-Star Baseball &#x27;05 | CCI | 🟢 Boots and runs | 50 |
| Alter Echo | CCI | 🟢 Boots and runs | 50 |
| American Chopper | CCI | 🟢 Boots and runs | 40 |
| American Chopper 2 Full Throttle | CCI | 🟢 Boots and runs | 49 |
| America’s Army:RoaS | CCI | 🔴 Crashes | 50 |
| AMF Bowling 2004 | CCI | 🟢 Boots and runs | 40 |
| AMF Xtreme Bowling 2006 | CCI | 🟢 Boots and runs | 50 |
| Amped | CCI | 🟢 Boots and runs | 50 |
| Amped 2 | CCI | 🟢 Boots and runs | 50 |
| And 1 StreetBall | CCI | 🟢 Boots and runs | 40 |
| Antz Extreme Racing | CCI | 🟢 Boots and runs | 49 |
| APEX | CCI | 🟢 Boots and runs | 30 |
| Aquaman: Battle for Atlantis | CCI | 🟢 Boots and runs | 50 |
| Arctic Thunder | CCI | 🟢 Boots and runs | 40 |
| Area51 | CCI | 🟢 Boots and runs | 50 |
| Arena Football™ | CCI | 🟢 Boots and runs | 40 |
| Armed &amp; Dangerous | CCI | 🟢 Boots and runs | 50 |
| Army Men Major Malfunction | CCI | 🟢 Boots and runs | 40 |
| Army Men®: Sarge&#x27;s War™ | CCI | 🟢 Boots and runs | 50 |
| Arx Fatalis | CCI | 🟢 Boots and runs | 49 |
| Atari Anthology | CCI | 🟢 Boots and runs | 50 |
| ATV: Quad Power Racing 2 | CCI | 🟢 Boots and runs | 50 |
| auto modellista | CCI | 🟢 Boots and runs | 40 |
| Avatar – The Last Airbender | CCI | 🟢 Boots and runs | 39 |
| AvP: Extinction | CCI | 🟢 Boots and runs | 40 |
| Azurik - Rise of Perathia | CCI | 🟢 Boots and runs | 50 |
| Backyard Wrestling | CCI | 🟢 Boots and runs | 40 |
| Backyard Wrestling 2 | CCI | 🟢 Boots and runs | 50 |
| Bad Boys Miami Takedown | CCI | 🟢 Boots and runs | 50 |
| Baldur&#x27;s Gate: Dark Alliance | CCI | 🟢 Boots and runs | 40 |
| Baldur&#x27;s Gate: Dark Alliance 2 | CCI | 🟢 Boots and runs | 40 |
| Barbie(tm) Horse | CCI | 🟢 Boots and runs | 49 |
| Batman Begins™ | CCI | 🟢 Boots and runs | 50 |
| Batman Dark Tomorrow | CCI | 🟢 Boots and runs | 40 |
| BATMAN VENGEANCE | CCI | 🟢 Boots and runs | 50 |
| Batman: Rise of Sin Tzu | CCI | 🟢 Boots and runs | 50 |
| Battle Engine Aquila | CCI | 🟢 Boots and runs | 40 |
| Battlefield 2 : Modern Combat | CCI | 🟢 Boots and runs | 40 |
| Battlestar Galactica | CCI | 🟢 Boots and runs | 55 |
| BeatDown - Fists of Vengeance | CCI | 🟢 Boots and runs | 50 |
| Beats of Rage for XBox | XBE folder | 🟢 Boots and runs | 60 |
| Beyond Good &amp; Evil | CCI | 🟢 Boots and runs | 39 |
| BIONICLE® | CCI | 🟢 Boots and runs | 40 |
| Black | XISO | 🟡 Black screen at 30 s | 50 |
| Black Stone | CCI | 🟢 Boots and runs | 50 |
| Blade II | CCI | 🟢 Boots and runs | 40 |
| Blazing Angels: SOWWII | CCI | 🟢 Boots and runs | 40 |
| BLiNX2 | CCI | 🟢 Boots and runs | 50 |
| BLiNX: the time sweeper | CCI | 🟢 Boots and runs | 50 |
| Blitz: The League | CCI | 🟡 Black screen at 30 s | 39 |
| Blood Omen 2 | CCI | 🟢 Boots and runs | 50 |
| Blood Wake | CCI | 🟢 Boots and runs | 50 |
| BloodRayne | CCI | 🟢 Boots and runs | 40 |
| BloodRayne 2 | CCI | 🟡 Black screen at 30 s | 40 |
| BLOODY ROAR extreme | CCI | 🟢 Boots and runs | 50 |
| Blowout | CCI | 🟢 Boots and runs | 40 |
| BMX XXX | CCI | 🟢 Boots and runs | 40 |
| BORG NUKEM | XBE folder | 🟢 Boots and runs | 58 |
| BPS Trophy Bass 2007 | CCI | 🟠 Exited / relaunched | 50 |
| BPS Trophy Hunter 2007 | CCI | 🟢 Boots and runs | 60 |
| BREAKDOWN | CCI | 🟢 Boots and runs | 50 |
| Breeders&#x27; Cup World Thoroughbred Champio | CCI | 🟢 Boots and runs | 49 |
| Broken Sword - The Sleeping Dragon | CCI | 🟢 Boots and runs | 44 |
| Brothers In Arms | CCI | 🟢 Boots and runs | 50 |
| Bruce Lee: QOD | CCI | 🟢 Boots and runs | 50 |
| Brute Force | CCI | 🟢 Boots and runs | 50 |
| Buffy : Chaos Bleeds | CCI | 🟢 Boots and runs | 50 |
| Buffy: The Vampire Slayer | CCI | 🟢 Boots and runs | 50 |
| Burger King: Big Bumpin | CCI | 🟢 Boots and runs | 50 |
| Burger King: Sneak King | CCI | 🟡 Black screen at 30 s | 50 |
| Burnout | CCI | 🟢 Boots and runs | 50 |
| Burnout 2 | CCI | 🟢 Boots and runs | 50 |
| Burnout 3 | CCI | 🟢 Boots and runs | 60 |
| Burnout Revenge | CCI | 🟢 Boots and runs | 49 |
| Cabela&#x27;s Big Game Hunter 2005 Adventures | CCI | 🟢 Boots and runs | 50 |
| Cabela&#x27;s Dangerous Hunts | CCI | 🟢 Boots and runs | 50 |
| Cabela&#x27;s Deer Hunt 2005 Season | CCI | 🟢 Boots and runs | 50 |
| Cabela&#x27;s Outdoor Adventures | CCI | 🟢 Boots and runs | 50 |
| Call of Cthulhu: Dark Corners of the Ear | CCI | 🟢 Boots and runs | 50 |
| Call of Duty 2: Big Red One (CE) | CCI | 🟢 Boots and runs | 50 |
| Call of Duty 3 | CCI | 🟢 Boots and runs | 50 |
| Call of Duty: Finest Hour | CCI | 🟢 Boots and runs | 60 |
| Capcom Classics Collection | CCI | 🟠 Exited / relaunched | 50 |
| Capcom Classics Vol. 2 | CCI | 🟠 Exited / relaunched | 60 |
| Capcom Fighting Evo./Jam | CCI | 🟢 Boots and runs | 50 |
| CAPCOM VS. SNK2 EO | CCI | 🟢 Boots and runs | 60 |
| Carmen SanDiego | CCI | 🟢 Boots and runs | 50 |
| Cars | CCI | 🟢 Boots and runs | 60 |
| Carve | CCI | 🟢 Boots and runs | 50 |
| Castlevania CoD | CCI | 🟡 Black screen at 30 s | 60 |
| Cat In The Hat | CCI | 🟢 Boots and runs | 50 |
| Catwoman | CCI | 🟢 Boots and runs | 60 |
| CDS II | CCI | 🟢 Boots and runs | 50 |
| Cel Damage | CCI | 🟢 Boots and runs | 50 |
| Celebrity Deathmatch | CCI | 🟢 Boots and runs | 50 |
| Championship Bowling | CCI | 🟢 Boots and runs | 60 |
| Charlie and the Chocolate Factory | CCI | 🟢 Boots and runs | 50 |
| Chase | CCI | 🟢 Boots and runs | 50 |
| Chessmaster | CCI | 🟢 Boots and runs | 60 |
| Chicago Enforcer | CCI | 🟠 Exited / relaunched | 60 |
| Chicken Little | CCI | 🟢 Boots and runs | 60 |
| CircusMaximus | CCI | 🟢 Boots and runs | 50 |
| Classified: The Sentinel Crisis | CCI | 🟢 Boots and runs | 50 |
| Close Combat: First to Fight | CCI | 🟢 Boots and runs | 60 |
| Codename: Kids Next Door | CCI | 🟢 Boots and runs | 60 |
| Cold Fear | CCI | 🟢 Boots and runs | 50 |
| Cold War | CCI | 🟢 Boots and runs | 60 |
| Colin McRae Rally 04 | CCI | 🟢 Boots and runs | 60 |
| Colin McRae Rally 2005 | CCI | 🟢 Boots and runs | 60 |
| Colin McRae Rally 3 | CCI | 🟢 Boots and runs | 50 |
| COMBAT | CCI | 🟢 Boots and runs | 60 |
| Combat Elite | CCI | 🟢 Boots and runs | 60 |
| Commandos 2 | CCI | 🟢 Boots and runs | 50 |
| Commandos SF | CCI | 🟢 Boots and runs | 50 |
| Conflict: Desert Storm | CCI | 🟡 Black screen at 30 s | 60 |
| Conflict: Global | CCI | 🟢 Boots and runs | 60 |
| Conflict:Vietnam | CCI | 🟢 Boots and runs | 60 |
| Conker: Live and Reloaded | CCI | 🟢 Boots and runs | 60 |
| Constantine | CCI | 🟢 Boots and runs | 60 |
| Corvette | CCI | 🟢 Boots and runs | 50 |
| Counter-Strike | CCI | 🟢 Boots and runs | 50 |
| Crash &#x27;n&#x27; Burn | CCI | 🟢 Boots and runs | 60 |
| Crash Bandicoot: tWoC | CCI | 🟢 Boots and runs | 50 |
| Crash Nitro Kart | CCI | 🟢 Boots and runs | 50 |
| Crash Tag Team Racing | CCI | 🟡 Black screen at 30 s | 50 |
| Crash Twinsanity | CCI | 🟢 Boots and runs | 60 |
| CRAZY TAXI 3 High Roller | CCI | 🟡 Black screen at 30 s | 60 |
| CrimeLife | CCI | 🟢 Boots and runs | 33 |
| Crimson Skies | CCI | 🟢 Boots and runs | 60 |
| CrimsonSea | CCI | 🟢 Boots and runs | 50 |
| CROUCHING TIGER | CCI | 🟢 Boots and runs | 50 |
| Crusty Demons | CCI | 🟢 Boots and runs | 60 |
| CSI: | CCI | 🟢 Boots and runs | 60 |
| CT Special Forces | CCI | 🟢 Boots and runs | 50 |
| Curious George | CCI | 🟢 Boots and runs | 60 |
| Curse - The Eye of Isis | CCI | 🟢 Boots and runs | 50 |
| D&amp;D Heroes | CCI | 🟢 Boots and runs | 60 |
| Dai Senryaku VII | CCI | 🟡 Black screen at 30 s | 60 |
| Dakar 2 | CCI | 🟢 Boots and runs | 60 |
| Dangerous 2 | CCI | 🟢 Boots and runs | 50 |
| Dark Angel Release | CCI | 🟢 Boots and runs | 60 |
| Dark Summit | CCI | 🟢 Boots and runs | 60 |
| Darkwatch | CCI | 🟢 Boots and runs | 60 |
| Dave Mirra Freestyle BMX 2 | CCI | 🟠 Exited / relaunched | 50 |
| Dead Man&#x27;s Hand | CCI | 🟢 Boots and runs | 60 |
| Dead or Alive 3 | CCI | 🟡 Black screen at 30 s | 50 |
| DEAD OR ALIVE ULTIMATE | CCI | 🟠 Exited / relaunched | 60 |
| DEAD OR ALIVE ULTIMATE | CCI | 🟠 Exited / relaunched | 60 |
| Dead or Alive XtremeBeachVolleyBall | CCI | 🟡 Black screen at 30 s | 50 |
| Dead To Rights | CCI | 🟢 Boots and runs | 50 |
| Dead To Rights 2 | CCI | 🟢 Boots and runs | 60 |
| Deathrow | CCI | 🟢 Boots and runs | 50 |
| Deer Hunt 2004 Season | CCI | 🟢 Boots and runs | 50 |
| Defender | CCI | 🟢 Boots and runs | 60 |
| Delta Force BHD | CCI | 🟢 Boots and runs | 60 |
| Destroy All Humans! | CCI | 🟢 Boots and runs | 60 |
| Destroy All Humans! 2 | CCI | 🟢 Boots and runs | 50 |
| Deus Ex: Invisible War | CCI | 🟢 Boots and runs | 60 |
| DiabloX | XBE folder | 🟠 Exited / relaunched | 60 |
| Digimon Rumble Arena 2 | CCI | 🟢 Boots and runs | 60 |
| DigimonWorld4 | CCI | 🟢 Boots and runs | 60 |
| Dinotopia: The Sunstone Odyssey | CCI | 🟢 Boots and runs | 50 |
| Disney Extreme Skate Adventure | CCI | 🟢 Boots and runs | 60 |
| DJFFNY | CCI | 🟢 Boots and runs | 59 |
| DOOM 3 | CCI | 🟢 Boots and runs | 50 |
| DOOM 3 RoE | CCI | 🟢 Boots and runs | 50 |
| Doom Legacy | XBE folder | 🔴 Crashes | 60 |
| Dr. Muto | CCI | 🟢 Boots and runs | 60 |
| Dragon Ball Z Sagas | CCI | 🟢 Boots and runs | 60 |
| Dragon&#x27;s Lair 3D | CCI | 🟢 Boots and runs | 50 |
| Drake | CCI | 🟢 Boots and runs | 60 |
| Dreamfall | CCI | 🟢 Boots and runs | 60 |
| Dredd vs Death | CCI | 🟢 Boots and runs | 60 |
| DRIV3R | CCI | 🟢 Boots and runs | 50 |
| Driver : Parallel Lines | CCI | 🟢 Boots and runs | 60 |
| Dynasty Warriors 5 | CCI | 🟢 Boots and runs | 50 |
| DynastyWarriors3 | CCI | 🟢 Boots and runs | 50 |
| DynastyWarriors4 | CCI | 🟢 Boots and runs | 50 |
| EA SPORTS FN 2 | CCI | 🟢 Boots and runs | 60 |
| EA SPORTS FN 3 | CCI | 🟢 Boots and runs | 60 |
| EA SPORTS™ RUGBY 2005 | CCI | 🟢 Boots and runs | 60 |
| Earned In Blood | CCI | 🟢 Boots and runs | 60 |
| Ed, Edd n Eddy: The MIS-EDventures | CCI | 🟠 Exited / relaunched | 60 |
| Egg Mania | CCI | 🟢 Boots and runs | 60 |
| Enclave | CCI | 🟢 Boots and runs | 60 |
| Enter The Matrix | CCI | 🟢 Boots and runs | 50 |
| Eragon | CCI | 🟢 Boots and runs | 60 |
| ESPN College Hoops | CCI | 🟢 Boots and runs | 60 |
| ESPN COLLEGE HOOPS 2K5 | CCI | 🟢 Boots and runs | 50 |
| ESPN Major League Baseball | CCI | 🟢 Boots and runs | 60 |
| ESPN Major League Baseball 2K5 | CCI | 🟢 Boots and runs | 60 |
| ESPN MLS Extratime 2002 | CCI | 🟢 Boots and runs | 60 |
| ESPN NBA 2K5 | CCI | 🟢 Boots and runs | 50 |
| ESPN NBA BASKETBALL | CCI | 🟢 Boots and runs | 60 |
| ESPN NHL 2K5 | CCI | 🟢 Boots and runs | 60 |
| ESPN NHL Hockey | CCI | 🟢 Boots and runs | 50 |
| Evil Dead: A Fistful Of Boomstick | CCI | 🟢 Boots and runs | 60 |
| Evil Dead: Regeneration | CCI | 🟢 Boots and runs | 60 |
| F1 2001 | CCI | 🟢 Boots and runs | 50 |
| Fable | CCI | 🟡 Black screen at 30 s | 49 |
| Fable: The Lost Chapters | CCI | 🟢 Boots and runs | 60 |
| Family Guy | CCI | 🟢 Boots and runs | 50 |
| Fantastic Four | CCI | 🟢 Boots and runs | 50 |
| FarCry Instincts | CCI | 🟢 Boots and runs | 60 |
| FarCry Instincts Evolution | CCI | 🟢 Boots and runs | 60 |
| FATAL FRAME | CCI | 🟢 Boots and runs | 60 |
| Fatal Frame 2 | CCI | 🟢 Boots and runs | 50 |
| FIFA 06 | CCI | 🟢 Boots and runs | 60 |
| FIFA STREET 2 | CCI | 🟢 Boots and runs | 49 |
| FIFA World Cup TM | CCI | 🟢 Boots and runs | 60 |
| Fight Night 2004 | CCI | 🟢 Boots and runs | 50 |
| FightClub | CCI | 🟢 Boots and runs | 60 |
| Final Fight Streetwise | CCI | 🟢 Boots and runs | 60 |
| Finding Nemo | CCI | 🔴 Crashes | 60 |
| Fireblade | CCI | 🟢 Boots and runs | 50 |
| FlatOut | CCI | 🟢 Boots and runs | 60 |
| Ford Mustang | CCI | 🟢 Boots and runs | 50 |
| Ford Racing 2 | CCI | 🟢 Boots and runs | 60 |
| Ford Racing 3 | CCI | 🟡 Black screen at 30 s | 49 |
| Ford Street Racing | CCI | 🟢 Boots and runs | 60 |
| Ford vs. Chevy | CCI | 🟢 Boots and runs | 50 |
| Forgotten Realms - D.S | CCI | 🟢 Boots and runs | 60 |
| Forza Motorsport | CCI | 🟢 Boots and runs | 60 |
| Freaky Flyers | CCI | 🟢 Boots and runs | 60 |
| Freedom Fighters | CCI | 🟢 Boots and runs | 60 |
| Freestyle MetalX | CCI | 🟢 Boots and runs | 50 |
| Frogger Ancient Shadow | CCI | 🟢 Boots and runs | 60 |
| Frogger Beyond | CCI | 🟢 Boots and runs | 60 |
| FROM RUSSIA WITH LOVE (TM) | CCI | 🟢 Boots and runs | 60 |
| Full Spectrum Warrior | CCI | 🟢 Boots and runs | 60 |
| Full Spectrum Warrior: Ten Hammers | CCI | 🟢 Boots and runs | 50 |
| Furious Karting | CCI | 🟠 Exited / relaunched | 50 |
| Futurama | CCI | 🟢 Boots and runs | 60 |
| Future Tactics: Uprising | CCI | 🟢 Boots and runs | 124 |
| Fuzion Frenzy | CCI | 🟢 Boots and runs | 60 |
| Gauntlet Dark Legacy | CCI | 🟢 Boots and runs | 60 |
| Gauntlet: Seven Sorrows | CCI | 🟡 Black screen at 30 s | 50 |
| Gene Troopers | CCI | 🟢 Boots and runs | 123 |
| GENMA ONIMUSHA | CCI | 🟢 Boots and runs | 60 |
| Getting Up: Contents Under Pressure | CCI | 🟢 Boots and runs | 60 |
| GHTP Max&#x27;d | CCI | 🟢 Boots and runs | 60 |
| Gladiator: SoV | CCI | 🟢 Boots and runs | 50 |
| Gladius™ | CCI | 🟢 Boots and runs | 60 |
| Goblin Commander | CCI | 🟢 Boots and runs | 60 |
| Godzilla: Melee | CCI | 🟢 Boots and runs | 181 |
| Godzilla: Save the Earth | CCI | 🟢 Boots and runs | 176 |
| GoldenEye: Rogue Agent | CCI | 🟢 Boots and runs | 266 |
| Grabbed by the Ghoulies | CCI | 🟢 Boots and runs | 60 |
| Grand Theft Auto III | XISO | 🟢 Boots and runs | 114 |
| Grand Theft Auto: Vice City | CCI | 🟢 Boots and runs | 60 |
| Gravity  Games | CCI | 🟢 Boots and runs | 60 |
| Greg Hastings&#x27; Tournament Paintball | CCI | 🟢 Boots and runs | 60 |
| Grooverider: Slot Car Thunder | CCI | 🟢 Boots and runs | 116 |
| GROUP-S | CCI | 🟢 Boots and runs | 60 |
| GTA San Andreas | CCI | 🟡 Black screen at 30 s | 38 |
| GuiltyGearX2#RELOAD | CCI | 🟢 Boots and runs | 60 |
| Gun Metal | CCI | 🟢 Boots and runs | 50 |
| GUNGRIFFON Allied Strike | CCI | 🟠 Exited / relaunched | 50 |
| GUNVALKYRIE | CCI | 🟡 Black screen at 30 s | 60 |
| Half - Life 2 | CCI | 🟢 Boots and runs | 60 |
| Half-LifeX | XBE folder | 🟠 Exited / relaunched | 60 |
| Halo | CCI | 🟢 Boots and runs | 142 |
| Halo 2 | XBE folder | 🟢 Boots and runs | 30 |
| Halo 2 Multiplayer Map Pack | CCI | 🟠 Exited / relaunched | 60 |
| Harry Potter And The C.O.S | CCI | 🟢 Boots and runs | 60 |
| Harry Potter: GOF | CCI | 🟢 Boots and runs | 110 |
| Harry Potter: POA | CCI | 🟢 Boots and runs | 60 |
| Harry Potter: SS | CCI | 🟢 Boots and runs | 50 |
| He-Man: Defender of Grayskull | XISO | 🟢 Boots and runs | 60 |
| He-Man: Defender of Grayskull | XISO | 🟡 Black screen at 30 s | 40 |
| He-Man: Defender of Grayskull | XBE folder | 🟢 Boots and runs | 58 |
| Headhunter: Redemption | CCI | 🟢 Boots and runs | 60 |
| Heroes of the Pacific | CCI | 🟢 Boots and runs | 60 |
| High Rollers Casino | CCI | 🟢 Boots and runs | 60 |
| Hitman Blood Money | CCI | 🟢 Boots and runs | 60 |
| Hitman Contracts | CCI | 🟡 Black screen at 30 s | 60 |
| Hitman2: Silent Assassin | CCI | 🔴 Crashes | 60 |
| Hoops 2K6 | CCI | 🟢 Boots and runs | 60 |
| Hoops 2K7 | CCI | 🟢 Boots and runs | 50 |
| Hot Wheels Stunt Track Challenge | CCI | 🟢 Boots and runs | 40 |
| Hummer | CCI | 🟢 Boots and runs | 49 |
| Hunter: Redeemer | CCI | 🟢 Boots and runs | 60 |
| Hunter: The Reckoning | CCI | 🟢 Boots and runs | 50 |
| I-Ninja | CCI | 🟢 Boots and runs | 50 |
| Ice Age 2 The Meltdown | CCI | 🟢 Boots and runs | 60 |
| IHRA | CCI | 🟢 Boots and runs | 60 |
| IHRA Pro 2005 | CCI | 🟢 Boots and runs | 50 |
| IHRA Sportsman | CCI | 🟢 Boots and runs | 60 |
| Imperfects | CCI | 🟢 Boots and runs | 60 |
| Indiana Jones | CCI | 🟡 Black screen at 30 s | 53 |
| Indigo Prophecy | CCI | 🟢 Boots and runs | 50 |
| IndyCar® Series 2005 | CCI | 🟢 Boots and runs | 60 |
| INDYCAR™ SERIES | CCI | 🟢 Boots and runs | 50 |
| Inside Pitch 2003 | CCI | 🟢 Boots and runs | 50 |
| Intellivision Lives! | CCI | 🟢 Boots and runs | 50 |
| Iron Phoenix | CCI | 🟢 Boots and runs | 56 |
| Jade Empire | CCI | 🟢 Boots and runs | 60 |
| James Bond 007: Everything or Nothing | CCI | 🟡 Black screen at 30 s | 40 |
| JAWS Unleashed | CCI | 🟢 Boots and runs | 60 |
| Jet Set Radio Future | CCI | 🟢 Boots and runs | 58 |
| Jet Set Radio Future | XBE folder | 🟢 Boots and runs | 60 |
| Juiced | CCI | 🟢 Boots and runs | 60 |
| Jurassic Park: Operation Genesis | CCI | 🟢 Boots and runs | 50 |
| Just Cause | CCI | 🟢 Boots and runs | 50 |
| Justice League Heroes | CCI | 🟢 Boots and runs | 60 |
| Kabuki Warriors | CCI | 🟢 Boots and runs | 60 |
| Kakuto Chojin | CCI | 🟢 Boots and runs | 50 |
| Karaoke Revolution | CCI | 🟢 Boots and runs | 50 |
| Kelly Slater&#x27;s Pro Surfer | CCI | 🟢 Boots and runs | 60 |
| kill.switch | CCI | 🟡 Black screen at 30 s | 40 |
| King Arthur | CCI | 🟢 Boots and runs | 50 |
| Kingdom Under Fire: Heroes | CCI | 🟢 Boots and runs | 50 |
| Kingdom Under Fire: The Crusaders | CCI | 🟢 Boots and runs | 60 |
| KIxxx 1.2 RC | XBE folder | 🟢 Boots and runs | 60 |
| Knockout Kings 2002 | CCI | 🟢 Boots and runs | 50 |
| KOF MAXIMUM IMPACT MANIAX | CCI | 🟡 Black screen at 30 s | 40 |
| KOTT2 | CCI | 🟢 Boots and runs | 50 |
| Kung Fu Chaos | CCI | 🟢 Boots and runs | 50 |
| LA Rush | CCI | 🟢 Boots and runs | 50 |
| Land of the Dead | CCI | 🔴 Crashes | 50 |
| Legends of Wrestling | CCI | 🟢 Boots and runs | 50 |
| Legends of Wrestling 2 | CCI | 🟢 Boots and runs | 60 |
| Lego Star Wars | CCI | 🟢 Boots and runs | 50 |
| LEGO Star Wars II | CCI | 🟢 Boots and runs | 60 |
| Leisure Suit Larry: MCL | CCI | 🟢 Boots and runs | 50 |
| Links 2004  | CCI | 🟢 Boots and runs | 50 |
| LoK: Defiance | CCI | 🟢 Boots and runs | 60 |
| Loons - The Fight For Fame | CCI | 🟢 Boots and runs | 50 |
| Lotus Challenge | CCI | 🟢 Boots and runs | 50 |
| M:I - OP SURMA | CCI | 🟢 Boots and runs | 60 |
| Mace Griffin Bounty Hunter | CCI | 🟢 Boots and runs | 50 |
| Mad Dash Racing | CCI | 🟢 Boots and runs | 60 |
| Madagascar | CCI | 🟢 Boots and runs | 60 |
| Madden NFL 09 | CCI | 🟢 Boots and runs | 60 |
| Mafia | CCI | 🟢 Boots and runs | 50 |
| Major League Baseball 2K5: WSE | CCI | 🟢 Boots and runs | 60 |
| Malice | CCI | 🟢 Boots and runs | 50 |
| Manhunt | CCI | 🟢 Boots and runs | 60 |
| MARVEL VS. CAPCOM2 | CCI | 🟢 Boots and runs | 40 |
| Marvel: Ultimate Alliance | CCI | 🟢 Boots and runs | 60 |
| Mat Hoffman&#x27;s Pro BMX 2 | CCI | 🟢 Boots and runs | 60 |
| Max Payne | CCI | 🟢 Boots and runs | 50 |
| Max Payne 2 | CCI | 🟢 Boots and runs | 50 |
| MAXIMUM CHASE | CCI | 🟢 Boots and runs | 50 |
| MechAssault | CCI | 🟢 Boots and runs | 60 |
| MechAssault2 | CCI | 🟠 Exited / relaunched | 60 |
| Medal Of Honor Frontline | CCI | 🟢 Boots and runs | 50 |
| Medal of Honor Rising Sun | CCI | 🟢 Boots and runs | 40 |
| Megaman Anniversary Collection | CCI | 🟢 Boots and runs | 60 |
| Memorick | CCI | 🟢 Boots and runs | 60 |
| Men Of Valor | CCI | 🟢 Boots and runs | 50 |
| Mercenaries | CCI | 🟢 Boots and runs | 40 |
| Metal Arms | CCI | 🟢 Boots and runs | 60 |
| metal slug 3 | CCI | 🟢 Boots and runs | 60 |
| MetalDungeon | CCI | 🟢 Boots and runs | 50 |
| MetalSlug4 | CCI | 🟢 Boots and runs | 50 |
| MetalSlug5Xbox | CCI | 🟢 Boots and runs | 60 |
| MGS2 SUBSTANCE | CCI | 🟢 Boots and runs | 50 |
| Midnight Club 2 | CCI | 🟢 Boots and runs | 50 |
| Midnight Club 3: DUB edition | CCI | 🟢 Boots and runs | 60 |
| Midtown Madness 3 | CCI | 🟢 Boots and runs | 60 |
| Midway Arcade Treasures 3 | CCI | 🔴 Crashes | 50 |
| Mike Tyson Heavyweight Boxing | CCI | 🟢 Boots and runs | 60 |
| Minority Report | CCI | 🟢 Boots and runs | 60 |
| MK Deadly Alliance | CCI | 🟢 Boots and runs | 49 |
| MK Shaolin Monks | CCI | 🟢 Boots and runs | 60 |
| MLB 2K7 | CCI | 🟢 Boots and runs | 50 |
| MOH European Assault | CCI | 🟢 Boots and runs | 50 |
| Mojo! | CCI | 🟢 Boots and runs | 50 |
| Monopoly Party | CCI | 🟢 Boots and runs | 60 |
| Monster 4x4: World Circuit | CCI | 🟢 Boots and runs | 60 |
| Monster Garage | CCI | 🟢 Boots and runs | 50 |
| Mortal Kombat 7 | CCI | 🟢 Boots and runs | 60 |
| Mortal Kombat: Deception | CCI | 🟢 Boots and runs | 60 |
| Motocross Mania 3 | CCI | 🟢 Boots and runs | 40 |
| MotoGP | CCI | 🟢 Boots and runs | 60 |
| MotoGP 2 | CCI | 🟢 Boots and runs | 60 |
| MotoGP 3 | CCI | 🟢 Boots and runs | 50 |
| MTV: Music Generator 3 - This is the Rem | CCI | 🟢 Boots and runs | 50 |
| MTX Mototrax | CCI | 🟢 Boots and runs | 60 |
| MURAKUMO | CCI | 🟢 Boots and runs | 50 |
| MVP 06 NCAA Baseball | CCI | 🟢 Boots and runs | 40 |
| MVP Baseball 2005 | CCI | 🟢 Boots and runs | 50 |
| MX 2002 with Ricky Carmichael | CCI | 🟢 Boots and runs | 50 |
| MX Superfly featuring Ricky Carmichael | CCI | 🟢 Boots and runs | 50 |
| MX Unleashed | CCI | 🟢 Boots and runs | 43 |
| MX vs ATV Unleashed | CCI | 🟢 Boots and runs | 60 |
| MX World Tour | CCI | 🟢 Boots and runs | 60 |
| Myst IV Revelation | CCI | 🟡 Black screen at 30 s | 50 |
| Namco Museum 50th Anniversary | CCI | 🟢 Boots and runs | 50 |
| NamcoMuseum | CCI | 🟢 Boots and runs | 50 |
| Narc | CCI | 🟢 Boots and runs | 60 |
| NASCAR 07 | CCI | 🟢 Boots and runs | 50 |
| NBA 2K7 | CCI | 🟢 Boots and runs | 60 |
| NBA Ballers: Phenom | CCI | 🟢 Boots and runs | 50 |
| NBA Inside Drive 2004 | CCI | 🟢 Boots and runs | 60 |
| NBA Jam 2004 | CCI | 🟢 Boots and runs | 50 |
| NBA LIVE 07 | CCI | 🟢 Boots and runs | 60 |
| NBA STARTING FIVE | CCI | 🟢 Boots and runs | 50 |
| NBA STREET V3 | CCI | 🟢 Boots and runs | 60 |
| NBA STREET Vol. 2 | CCI | 🟢 Boots and runs | 60 |
| NBA2NIGHT 2002 | CCI | 🟢 Boots and runs | 60 |
| NCAA CB 2K3 | CCI | 🟢 Boots and runs | 60 |
| NCAA® Football 08 | CCI | 🟢 Boots and runs | 50 |
| Need For Speed - M.W - B.E | CCI | 🟢 Boots and runs | 50 |
| Need For Speed - Underground 2 (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| New Legends | CCI | 🟠 Exited / relaunched | 50 |
| NFL STREET | CCI | 🟢 Boots and runs | 60 |
| NFL STREET 2 | CCI | 🟢 Boots and runs | 50 |
| NFS Hot Pursuit 2 | CCI | 🟢 Boots and runs | 50 |
| NFS:Underground | CCI | 🟢 Boots and runs | 60 |
| NFS_Carbon | CCI | 🟢 Boots and runs | 50 |
| NHL Hitz 2002 | CCI | 🟡 Black screen at 30 s | 60 |
| NHL Rivals 2004 | CCI | 🟢 Boots and runs | 60 |
| Nickelodeon Party Blast | CCI | 🟢 Boots and runs | 58 |
| Night Caster - D.T.D | CCI | 🟢 Boots and runs | 50 |
| NightCaster2 | CCI | 🟢 Boots and runs | 50 |
| NINJA GAIDEN | CCI | 🟢 Boots and runs | 60 |
| NINJA GAIDEN Black | CCI | 🟢 Boots and runs | 50 |
| Obscure | CCI | 🟢 Boots and runs | 60 |
| Oddworld: Munch&#x27;s Oddysee | CCI | 🟢 Boots and runs | 50 |
| Operation Flashpoint: Elite | CCI | 🟢 Boots and runs | 50 |
| OTOGI | CCI | 🟢 Boots and runs | 50 |
| OTOGI2 | CCI | 🟢 Boots and runs | 50 |
| Out of This World X | XBE folder | 🟡 Black screen at 30 s | 12 |
| OUTLAW GOLF | CCI | 🟢 Boots and runs | 60 |
| OUTLAW GOLF | CCI | 🟡 Black screen at 30 s | 60 |
| Outlaw Golf 2 | CCI | 🟢 Boots and runs | 50 |
| Outlaw Tennis | CCI | 🟢 Boots and runs | 60 |
| Outlaw Volleyball | CCI | 🟢 Boots and runs | 50 |
| Outlaw Volleyball | CCI | 🟢 Boots and runs | 60 |
| Outrun 2006 - Coast 2 Coast (GLO) | XBE folder | 🟠 Exited / relaunched | 60 |
| outrun arcade | XBE folder | 🟢 Boots and runs | 60 |
| OutRun2 | CCI | 🟢 Boots and runs | 52 |
| Over the Hedge | CCI | 🟢 Boots and runs | 50 |
| Pac-Man World 2 | CCI | 🟢 Boots and runs | 50 |
| Pac-Man World 3 (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| Painkiller | CCI | 🟢 Boots and runs | 60 |
| Panzer Dragoon ORTA | CCI | 🟢 Boots and runs | 50 |
| Pariah | CCI | 🟢 Boots and runs | 50 |
| Peter Jackson&#x27;s King Kong official Game  | CCI | 🟢 Boots and runs | 83 |
| phantomcrash | CCI | 🟢 Boots and runs | 56 |
| PhantomDust | CCI | 🟢 Boots and runs | 50 |
| Pinball Hall of Fame | CCI | 🟢 Boots and runs | 50 |
| Pirates of the Caribbean | CCI | 🟢 Boots and runs | 57 |
| Pirates: The Legend of Black Kat | CCI | 🟢 Boots and runs | 40 |
| Pitfall: The Lost Expedition | CCI | 🟢 Boots and runs | 60 |
| Playboy the Mansion | CCI | 🟢 Boots and runs | 50 |
| Pocketbike Racer | CCI | 🟢 Boots and runs | 60 |
| Powerdrome | CCI | 🟢 Boots and runs | 50 |
| Predator | CCI | 🟢 Boots and runs | 50 |
| Prince of Persia WW | CCI | 🟡 Black screen at 30 s | 60 |
| Prince of Persia: T2T | CCI | 🟢 Boots and runs | 50 |
| Prince of Persia: The Sands of Time | CCI | 🟢 Boots and runs | 60 |
| Prisoner Of War | CCI | 🟢 Boots and runs | 60 |
| PROCAST | CCI | 🟢 Boots and runs | 60 |
| Project Gotham Racing | CCI | 🟡 Black screen at 30 s | 50 |
| Project Gotham Racing | CCI | 🟡 Black screen at 30 s | 50 |
| Project Gotham Racing | XBE folder | 🔴 Crashes | 60 |
| Project Gotham Racing 2 | CCI | 🟢 Boots and runs | 49 |
| Project: Snowblind | CCI | 🟢 Boots and runs | 50 |
| ProStroke Golf | CCI | 🟢 Boots and runs | 50 |
| PsiOps | CCI | 🟢 Boots and runs | 50 |
| PSO | CCI | 🟢 Boots and runs | 60 |
| Psychonauts | CCI | 🟢 Boots and runs | 50 |
| Pulse Racer | CCI | 🔴 Crashes | 60 |
| PUMP IT UP: EXCEED | CCI | 🟢 Boots and runs | 60 |
| Pure Pinball | CCI | 🟢 Boots and runs | 50 |
| Quake II | XBE folder | 🟠 Exited / relaunched | 60 |
| Quake III Arena | XBE folder | 🔴 Crashes | 55 |
| Quantum Redshift | CCI | 🟢 Boots and runs | 50 |
| Quidditch World Cup | CCI | 🟢 Boots and runs | 50 |
| R:RACING EVOLUTION | CCI | 🟢 Boots and runs | 60 |
| Race Driver | CCI | 🟢 Boots and runs | 60 |
| Rainbow Six - Critical Hour | XBE folder | 🔴 Crashes | 40 |
| Rainbow Six - Lockdown | XBE folder | 🔴 Crashes | 49 |
| Rainbow Six 3 | XBE folder | 🟢 Boots and runs | 50 |
| Rainbow Six 3 - Black Arrow | XBE folder | 🟢 Boots and runs | 49 |
| RalliSport Challenge | CCI | 🟢 Boots and runs | 50 |
| RalliSport Challenge 2 | CCI | 🟢 Boots and runs | 50 |
| Rally Fusion : Race Of Champions | CCI | 🟢 Boots and runs | 50 |
| Rapala Pro Fishing | CCI | 🟢 Boots and runs | 50 |
| Ratatouille | CCI | 🟢 Boots and runs | 50 |
| Rayman 3 - Hoodlum Havoc (USA-JPN) | XBE folder | 🟠 Exited / relaunched | 60 |
| Rayman Arena | CCI | 🟢 Boots and runs | 50 |
| Raze&#x27;s Hell | CCI | 🟢 Boots and runs | 50 |
| Real World Golf | CCI | 🟢 Boots and runs | 50 |
| Red Dead Revolver | CCI | 🟢 Boots and runs | 39 |
| Red Faction® II | CCI | 🟢 Boots and runs | 60 |
| Red Ninja: End of Honor | CCI | 🟢 Boots and runs | 50 |
| RedCard | CCI | 🟢 Boots and runs | 50 |
| Reign Of Fire | CCI | 🟢 Boots and runs | 50 |
| Republic Commando (Demo) | XBE folder | 🟢 Boots and runs | 3410 |
| Reservoir Dogs | CCI | 🟢 Boots and runs | 60 |
| Rise of the Triad X | XBE folder | 🟢 Boots and runs | 55 |
| RoadKill | CCI | 🟢 Boots and runs | 50 |
| Robin Hood:DotC | CCI | 🟢 Boots and runs | 50 |
| Robocop | CCI | 🟢 Boots and runs | 40 |
| Robotech - Battlecry (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| Robotech Invasion | CCI | 🟢 Boots and runs | 60 |
| Robots | CCI | 🟢 Boots and runs | 50 |
| Rocky | CCI | 🟢 Boots and runs | 50 |
| Rocky Legends | CCI | 🟢 Boots and runs | 39 |
| Rogue Ops | CCI | 🟢 Boots and runs | 60 |
| Rogue Trooper | CCI | 🟢 Boots and runs | 50 |
| Rollercoaster Tycoon | CCI | 🟠 Exited / relaunched | 50 |
| Room Zoom - Race for Impact | CCI | 🟢 Boots and runs | 40 |
| Rugby 06 (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| Run Like Hell | CCI | 🟢 Boots and runs | 60 |
| Samurai ShoDown V | CCI | 🟢 Boots and runs | 50 |
| SamuraiWarriors | CCI | 🟢 Boots and runs | 49 |
| Scaler | CCI | 🟢 Boots and runs | 50 |
| Scarface | CCI | 🟡 Black screen at 30 s | 50 |
| Scooby-Doo!: Night of 100 Frights | CCI | 🟢 Boots and runs | 60 |
| Scooby-Doo!™ Mystery Mayhem | CCI | 🔴 Crashes | 60 |
| Scooby-Doo!™ Unmasked | CCI | 🟢 Boots and runs | 50 |
| Scrapland | CCI | 🟢 Boots and runs | 50 |
| Seablade | CCI | 🟢 Boots and runs | 50 |
| Second Sight | CCI | 🟠 Exited / relaunched | 60 |
| Secret Weapons Over Normandy | CCI | 🟢 Boots and runs | 49 |
| Sega Soccer Slam | CCI | 🟢 Boots and runs | 60 |
| segaGT 2002 | CCI | 🟢 Boots and runs | 60 |
| segaGTOnline | CCI | 🟢 Boots and runs | 50 |
| Serious Sam | CCI | 🔴 Crashes | 60 |
| Serious Sam 2 | CCI | 🟢 Boots and runs | 60 |
| Shadow The Hedgehog | CCI | 🟢 Boots and runs | 60 |
| Shamu&#x27;s Deep Sea Adventures | CCI | 🟢 Boots and runs | 50 |
| Shark Tale | CCI | 🟢 Boots and runs | 50 |
| Shattered Union | CCI | 🟢 Boots and runs | 60 |
| Shellshock NAM&#x27;67 | CCI | 🟢 Boots and runs | 50 |
| Shenmue II | CCI | 🟢 Boots and runs | 60 |
| SHOWDOWN: LEGENDS OF WRESTLING | CCI | 🟢 Boots and runs | 50 |
| Shrek | CCI | 🟢 Boots and runs | 60 |
| Shrek 2 (USA-JPN) | XBE folder | 🟠 Exited / relaunched | 60 |
| Shrek Super Party | CCI | 🟢 Boots and runs | 60 |
| Shrek SuperSlam | CCI | 🟢 Boots and runs | 50 |
| Sid Meier&#x27;s Pirates! ™ | CCI | 🟢 Boots and runs | 60 |
| SILENT HILL 2 | CCI | 🟢 Boots and runs | 50 |
| Silent Hill 4 - The Room (USA-JPN) | XBE folder | 🟠 Exited / relaunched | 59 |
| Silent Scope Complete | CCI | 🟢 Boots and runs | 50 |
| Slugfest 2006 | CCI | 🟢 Boots and runs | 60 |
| SlugfestLoaded | CCI | 🟢 Boots and runs | 60 |
| sm64 | XBE folder | 🟢 Boots and runs | 60 |
| Smashing Drive | CCI | 🟢 Boots and runs | 50 |
| Sneakers | CCI | 🟢 Boots and runs | 50 |
| Sniper Elite (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| SNK VS. CAPCOM SVC CHAOS | CCI | 🟢 Boots and runs | 60 |
| SO:RM | CCI | 🟢 Boots and runs | 50 |
| Soldier of Fortune II | CCI | 🟢 Boots and runs | 50 |
| Sonic CD | XBE folder | 🟠 Exited / relaunched | 60 |
| Sonic Mega Collection Plus (GLO) | XBE folder | 🟠 Exited / relaunched | 56 |
| SONICHEROES | CCI | 🟢 Boots and runs | 55 |
| SOULCALIBUR2 | XBE folder | 🟢 Boots and runs | 60 |
| Spartan: Total Warrior | CCI | 🟢 Boots and runs | 60 |
| Spawn - Armageddon (USA) | XBE folder | 🟠 Exited / relaunched | 60 |
| Speed Kings (USA) | XBE folder | 🟠 Exited / relaunched | 59 |
| Sphinx And The Cursed Mummy (USA-JPN) | XBE folder | 🟠 Exited / relaunched | 60 |
| SpiderMan | XBE folder | 🟢 Boots and runs | 60 |
| SpiderMan 2 | XBE folder | 🟢 Boots and runs | 60 |
| Spikeout Battle Street | XBE folder | 🟢 Boots and runs | 59 |
| Splashdown | XBE folder | 🟢 Boots and runs | 60 |
| Splinter Cell | XBE folder | 🟢 Boots and runs | 60 |
| Splinter Cell - Chaos Theory | XBE folder | 🟠 Exited / relaunched | 60 |
| Splinter Cell - Double Agent | XBE folder | 🟢 Boots and runs | 50 |
| Splinter Cell - Pandora Tomarrow | XBE folder | 🟠 Exited / relaunched | 46 |
| SpongeBob - Battle For Bikini Bottom | XBE folder | 🟢 Boots and runs | 50 |
| SpongeBob - Lights Camera PANTS | XBE folder | 🟢 Boots and runs | 50 |
| SpongeBob Squarepants - The Movie | XBE folder | 🟢 Boots and runs | 50 |
| Spy Hunter | XBE folder | 🟢 Boots and runs | 46 |
| Spy Hunter - Nowhere To Run | XBE folder | 🟢 Boots and runs | 50 |
| Spy Hunter 2 | XBE folder | 🟢 Boots and runs | 46 |
| Spy Vs Spy | XBE folder | 🟢 Boots and runs | 50 |
| Spyro - A Hero&#x27;s Tail | XBE folder | 🟢 Boots and runs | 49 |
| SSX 3 | XBE folder | 🟢 Boots and runs | 50 |
| SSX On Tour | XBE folder | 🟢 Boots and runs | 49 |
| SSX Tricky | XBE folder | 🟢 Boots and runs | 50 |
| Star Wars - Battlefront 2 | XBE folder | 🟢 Boots and runs | 50 |
| Star Wars - Jedi Academy | XBE folder | 🟢 Boots and runs | 50 |
| Star Wars - Jedi Outcast | XBE folder | 🟢 Boots and runs | 50 |
| Star Wars - Jedi Starfighter | XBE folder | 🟢 Boots and runs | 60 |
| Star Wars - Knights of the Old Republic | XBE folder | 🟢 Boots and runs | 46 |
| Star Wars - Obi Wan | XBE folder | 🟢 Boots and runs | 50 |
| Star Wars - Republic Commando | XBE folder | 🟢 Boots and runs | 50 |
| Star Wars - Starfighter SE | XBE folder | 🟢 Boots and runs | 50 |
| Star Wars - The Clone Wars | XBE folder | 🟢 Boots and runs | 689 |
| Star Wars BattleFront | XISO | 🟢 Boots and runs | 60 |
| Star Wars Episode III | XBE folder | 🟠 Exited / relaunched | 50 |
| Star Wars: KotOR II - Restored | XBE folder | 🟢 Boots and runs | 50 |
| State Of Emergency | XBE folder | 🟢 Boots and runs | 50 |
| Still Life | XBE folder | 🟢 Boots and runs | 50 |
| Stranger&#x27;s Wrath | CCI | 🟢 Boots and runs | 50 |
| Street Fighter Anniversary Collection | XBE folder | 🟠 Exited / relaunched | 40 |
| Street Hoops | XBE folder | 🟢 Boots and runs | 50 |
| Street Racing Syndicate | XBE folder | 🟢 Boots and runs | 50 |
| Strike Force Bowling | XBE folder | 🟢 Boots and runs | 46 |
| Stubbs the Zombie | XBE folder | 🟢 Boots and runs | 30 |
| Sudeki | XBE folder | 🟢 Boots and runs | 46 |
| Super Bubble Pop | XBE folder | 🟢 Boots and runs | 50 |
| Super Mario War 1.8 | XBE folder | 🟢 Boots and runs | 49 |
| Super Mario War 1.8 Beta 1 | XBE folder | 🟢 Boots and runs | 40 |
| Super Mario War 1.8 Halloween Edition | XBE folder | 🟢 Boots and runs | 50 |
| Super Mario World X | XBE folder | 🟢 Boots and runs | 50 |
| Super Monkey Ball Deluxe | XBE folder | 🟢 Boots and runs | 40 |
| Superman - The Man Of Steel | XBE folder | 🟢 Boots and runs | 50 |
| Superman Returns | XBE folder | 🟢 Boots and runs | 40 |
| SX Superstar | XBE folder | 🟢 Boots and runs | 40 |
| Taito Legends | XBE folder | 🟢 Boots and runs | 50 |
| Tak - The Great Juju Challenge | XBE folder | 🟡 Black screen at 30 s | 40 |
| Tak 2 - Staff Of Dreams | XBE folder | 🟢 Boots and runs | 50 |
| TaoFang - Fist of the Lotus | XBE folder | 🟢 Boots and runs | 50 |
| Teen Titans | XBE folder | 🟢 Boots and runs | 50 |
| Teenage Mutant Ninja Turtles | XBE folder | 🟢 Boots and runs | 50 |
| Tennis Master Series 2003 | XBE folder | 🟢 Boots and runs | 50 |
| Terminator 3 - Rise Of The Machines | XBE folder | 🟢 Boots and runs | 50 |
| Terminator 3 - The Redemption | XBE folder | 🟢 Boots and runs | 40 |
| Test Drive | XBE folder | 🟢 Boots and runs | 40 |
| Test Drive - Eve of Destruction | XBE folder | 🟠 Exited / relaunched | 40 |
| Test Drive Offroad - Wide Open | XBE folder | 🟢 Boots and runs | 40 |
| Tetris World | XBE folder | 🟠 Exited / relaunched | 49 |
| The Bards Tale | XBE folder | 🟢 Boots and runs | 50 |
| The Chronicles Narnia | XBE folder | 🟢 Boots and runs | 50 |
| The Chronicles of Riddick | XBE folder | 🟢 Boots and runs | 52 |
| The Da Vinci Code | XBE folder | 🟢 Boots and runs | 50 |
| The Elder Scrolls III - Morrowind | XBE folder | 🟢 Boots and runs | 35 |
| The Elder Scrolls III - Morrowind GOTY | XBE folder | 🟢 Boots and runs | 60 |
| The Godfather | XBE folder | 🟡 Black screen at 30 s | 50 |
| The Great Escape | XBE folder | 🟢 Boots and runs | 40 |
| The Guy Game | XBE folder | 🟢 Boots and runs | 60 |
| The Hobbit | XBE folder | 🟢 Boots and runs | 49 |
| The House Of The Dead 3 | XBE folder | 🟢 Boots and runs | 50 |
| The Hulk | CCI | 🟢 Boots and runs | 50 |
| The Hustle - Detroit Streets | XBE folder | 🟢 Boots and runs | 60 |
| The Incredible Hulk - Ultimate Destructi | XBE folder | 🟢 Boots and runs | 50 |
| The Incredibles | XBE folder | 🟢 Boots and runs | 39 |
| The Incredibles - Rise Of The Underminer | XBE folder | 🟢 Boots and runs | 60 |
| The Italian Job | XBE folder | 🟢 Boots and runs | 40 |
| The Matrix - Path of Neo | XBE folder | 🟢 Boots and runs | 50 |
| The Nightmare Before Christmas | XBE folder | 🟡 Black screen at 30 s | 50 |
| The Punisher | XBE folder | 🟢 Boots and runs | 40 |
| The Red Star | XBE folder | 🟢 Boots and runs | 56 |
| The Sims | XBE folder | 🟢 Boots and runs | 50 |
| The Sims - Bustin Out | XBE folder | 🟢 Boots and runs | 56 |
| The Sims 2 | XBE folder | 🟠 Exited / relaunched | 36 |
| The Suffering | XBE folder | 🟢 Boots and runs | 47 |
| The Suffering - Ties That Bind | XBE folder | 🟢 Boots and runs | 60 |
| The Thing | XBE folder | 🟢 Boots and runs | 50 |
| The Urbz - Sims in the City | XBE folder | 🟢 Boots and runs | 50 |
| The Warriors | XBE folder | 🟡 Black screen at 30 s | 36 |
| Thrillville | XBE folder | 🟢 Boots and runs | 40 |
| THUG 2 | XISO | 🟢 Boots and runs | 50 |
| TimeSplitters 2 | XISO | 🟢 Boots and runs | 60 |
| TimeSplitters FP | XISO | 🟢 Boots and runs | 60 |
| TMNT - Mutant Melee | XBE folder | 🟢 Boots and runs | 40 |
| TMNT 2 - Battle Nexus | XBE folder | 🟢 Boots and runs | 47 |
| TMNT 3 - Mutant Nightmare | XBE folder | 🟢 Boots and runs | 50 |
| TOCA Race Driver 2 | XBE folder | 🟢 Boots and runs | 46 |
| TOCA Race Driver 3 | XBE folder | 🟢 Boots and runs | 46 |
| ToeJam &amp; Earl III - Mission to Earth | XBE folder | 🟢 Boots and runs | 50 |
| Tom And Jerry - War Of The Whiskers | XBE folder | 🟢 Boots and runs | 37 |
| Tomb Raider (OpenLara) | XBE folder | 🟢 Boots and runs | 50 |
| Tomb Raider: Legend | CCI | 🟡 Black screen at 30 s | 50 |
| Tony Hawk&#x27;s Pro Skater 2X | XISO | 🟢 Boots and runs | 60 |
| Tony Hawk&#x27;s Pro Skater 3 | XISO | 🟢 Boots and runs | 50 |
| Tony Hawk&#x27;s Pro Skater 4 | XISO | 🟢 Boots and runs | 50 |
| Tony Hawk&#x27;s Project 8 | XBE folder | 🟢 Boots and runs | 46 |
| Tony Hawk&#x27;s Underground | XISO | 🟢 Boots and runs | 60 |
| Top Spin | XBE folder | 🟠 Exited / relaunched | 60 |
| Torino 2006 | XBE folder | 🟢 Boots and runs | 50 |
| Tork - Prehistoric Punk | XBE folder | 🟢 Boots and runs | 56 |
| Total Immersion Racing | XBE folder | 🟢 Boots and runs | 46 |
| Total Overdose | XBE folder | 🟢 Boots and runs | 50 |
| Totaled | XBE folder | 🟢 Boots and runs | 46 |
| Toxic Grind | XBE folder | 🟢 Boots and runs | 50 |
| Transworld Snowboarding | XBE folder | 🟠 Exited / relaunched | 46 |
| Transworld Surf | XBE folder | 🟢 Boots and runs | 46 |
| Trivial Pursuit Unhinged | XBE folder | 🟡 Black screen at 30 s | 40 |
| True Crime - New York City | XBE folder | 🟡 Black screen at 30 s | 46 |
| True Crime - Streets of LA | XBE folder | 🟢 Boots and runs | 50 |
| Turok - Evolution | XBE folder | 🟢 Boots and runs | 60 |
| UFC Tapout | XBE folder | 🟢 Boots and runs | 56 |
| UFC Tapout 2 | XBE folder | 🟢 Boots and runs | 47 |
| Unreal Championship | XBE folder | 🟢 Boots and runs | 60 |
| Unreal Championship 2 | XBE folder | 🟢 Boots and runs | 50 |
| Unreal II - The Awakening | XBE folder | 🟢 Boots and runs | 50 |
| Urban Chaos - Riot Response | XBE folder | 🟢 Boots and runs | 56 |
| Van Helsing | XBE folder | 🟢 Boots and runs | 40 |
| Vexx | XBE folder | 🟢 Boots and runs | 46 |
| Vietcong - Purple Haze | XBE folder | 🟢 Boots and runs | 44 |
| Virtual Pool Tournament Edition | XBE folder | 🟢 Boots and runs | 56 |
| Volvo - Drive for Life | XBE folder | 🟢 Boots and runs | 46 |
| Voodoo Vince | XBE folder | 🟠 Exited / relaunched | 50 |
| VRally 3 | XBE folder | 🟢 Boots and runs | 50 |
| Wakeboarding Unleashed | XBE folder | 🟢 Boots and runs | 50 |
| Wallace and Gromit | XBE folder | 🟢 Boots and runs | 50 |
| Wallace And Gromit in Project Zoo | XBE folder | 🟢 Boots and runs | 50 |
| Warpath | XBE folder | 🟢 Boots and runs | 60 |
| Whacked | XBE folder | 🟢 Boots and runs | 57 |
| Whiplash | XBE folder | 🟢 Boots and runs | 56 |
| WhiteOut | XBE folder | 🟢 Boots and runs | 40 |
| Winter Sports 2002 | CCI | 🟢 Boots and runs | 60 |
| Wolfenstein | CCI | 🟢 Boots and runs | 50 |
| Wolfenstein 3D | XBE folder | 🟠 Exited / relaunched | 59 |
| World War II Combat - Iwo Jima | XBE folder | 🟢 Boots and runs | 36 |
| World War II Combat - Road To Berlin | XBE folder | 🟢 Boots and runs | 40 |
| Worms 3D | XBE folder | 🟢 Boots and runs | 56 |
| Worms 4 - Mayhem | XBE folder | 🟢 Boots and runs | 57 |
| Worms Forts - Under Siege | XBE folder | 🟢 Boots and runs | 50 |
| Wreckless - The Yakuza Missions | XBE folder | 🟢 Boots and runs | 56 |
| Wrestlemania 21 | XBE folder | 🟢 Boots and runs | 40 |
| WWE Raw 2 | XBE folder | 🟢 Boots and runs | 50 |
| WWF Raw | XBE folder | 🟢 Boots and runs | 60 |
| X-Men - Next Dimension | XBE folder | 🟢 Boots and runs | 50 |
| X-Men - The Ofiicial Game | XBE folder | 🟢 Boots and runs | 50 |
| X-Men Legends | XBE folder | 🟢 Boots and runs | 50 |
| X-Men Legends II - Rise of Apocalypse | XBE folder | 🟢 Boots and runs | 60 |
| X2 - Wolverines Revenge | XBE folder | 🟢 Boots and runs | 50 |
| xBermuda | XBE folder | 🟢 Boots and runs | 60 |
| Xbox Live Arcade | XBE folder | 🟠 Exited / relaunched | 40 |
| XbPaprium | XBE folder | 🟢 Boots and runs | 55 |
| xDuke | XBE folder | 🟢 Boots and runs | 60 |
| xHexen II | XBE folder | 🟢 Boots and runs | 50 |
| XIII | XBE folder | 🟢 Boots and runs | 50 |

</details>
