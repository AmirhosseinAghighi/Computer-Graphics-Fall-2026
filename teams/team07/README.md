# team07 · Twin Office Towers

This folder belongs to your team alone. Do not change anything outside
`teams/team07/`; CI rejects a pull request that does.

## Members

| Name | Student ID | GitHub login |
|---|---|---|
| Moein Enayati | 40231039 | moeinEN |
| Amirhossein Aghighi | 40231038 | AmirhosseinAghighi |

## Place

- Plot CO-1, 80 × 100 m
- Office Tower (`office-tower`)

Two 16 m wide office towers frame a public plaza. Their narrow window bays, continuous metal ribs, and North Tower antenna take cues from the original World Trade Center. In each tower, switchback stairs connect the lobby and six floors. The South Tower has six themed interiors, and the North Tower houses the Pied Piper headquarters on its first floor. The third main model is an executive aircraft parked at a marked boarding apron.

Use `build/citylab --team team07 --walk` to start at the gate. Take the wide steps up to the plaza or turn left before the steps and enter the door marked **B1**. The Backrooms maze runs under the plaza, both towers and the apron. The same door leads back to the street. Follow the exit signs near the front of the maze.

CityLab keeps walking feet at or above street height. The plaza sits 2.94 m above the street so the entire lower level is walkable. The roof heights above the street are unchanged. The basement has an 80 × 86 m footprint, with two solid cores beneath the North Tower.

### South Tower directory

| Floor | Interior | What to look for |
|---|---|---|
| 6 | Luna Residence | Moonlit apartment with a low platform bed, wraparound windows, a lounge and a kitchen |
| 5 | Matrix | Black marble arcade, brass lift doors, falling green code and a three-screen terminal |
| 4 | Bureau | Suspended monolith, drifting records and red-lit concrete archive |
| 3 | Phase Lab | Animated blue and orange fields, observation windows and a cube on a pressure pad |
| 2 | Decisions | Vintage terminals and two branching corridors through doors 219 and 220 |
| 1 | Dunder Mifflin | Reception, sales desks, private offices, kitchen, restrooms and annex |

The lab fields and pressure pad are visual features. The office corridors, tower stairs and maze use the standard walking controls.

The first floor above the South Tower lobby uses “The Office Set (NBC)” from the supplied SketchUp model. Climb the first switchback and follow the front windows to the Dunder Mifflin sign. Turn through the open doorway to reach reception and the two groups of sales desks. Michael’s office and the conference room sit along one side. The kitchen leads to the annex and vending machines.

On floor 5, turn into the open space past the last pair of columns and follow the brass lines to the terminal. The lift doors are decorative. The stairs continue up to the apartment.

At the top of the stairs on floor 6, follow the timber screen into the apartment. Look across the bed toward the wide window for the clearest view of the moon. The skyline and passing traffic shift against the moon as you move around the room.

### North Tower: Pied Piper headquarters

Enter the left tower with the roof antenna and climb the first switchback. The stairs deliver you facing the lit sign and the lounge. Turn left past the ping-pong table for the kitchen, or walk down the main aisle: the desk islands are on the left, the glass conference room (the PiperNet war room) on the right, and the timber steps with the green mural at the far end. Richard's glass office is in the back corner beside the stairwell. The lobby and floors 2–6 are unfurnished.

The room follows the city clock. By day the sun throws moving window patches on the floor; after dark the lamps, monitors and signs take over. Use F7 to skip an hour.

**Interactions.** Look at something and a small **F** key cap appears above it when it can be used.

| Where | What happens |
|---|---|
| Steel console at the head of the aisle | Starts *The Last Build* |
| Kitchen | The espresso machine pulls a cup |
| Black desk by the stairs | Gilfoyle's desk: ask Son of Anton a question; play the next chess move |
| Dinesh's desk, chat screen | Dinesh-bot and Gilfoyle-bot talk to each other |
| Desk with the tablet, second island | SeeFood decides: hotdog or not hotdog |
| Conference room | Changes the slide |
| Richard's office | Switches the desk lamp |
| Ping-pong table | Serves the ball |
| Display case by the brick wall | Wakes up a relic of the New Internet |
| Beside Richard's office | Rings the ship-it gong |

**The Last Build** takes 60 to 90 seconds and never blocks walking. Start it at the console and watch the screens switch over. When the lights turn red, the console and the monitors say how to stop it. There are three endings: kill Son of Anton at Gilfoyle's desk, bring the orange drive from Richard's desk back to the console, or wait too long. F8 resets everything.

### Passenger flight

Turn right from the main path and follow the stripe across the apron to the boarding stairs. Step through the open cabin door into the central aisle. Press **P** to start a 40-second passenger ride. Watch the skyline through the side windows or walk forward to the cockpit. The cabin screens show takeoff, cruise and landing.

The scenery moves around the cabin while the aircraft stays on the apron in the shared city. Steering is automatic. Press **P** again or leave the cabin to end the ride early.

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | Twin walkable towers, six themed interiors, the B1 maze and a passenger flight | Layout review |
| 2 | | |
| 3 | | |

## Keys

| Key | What it does |
|---|---|
| W, A, S, D | Walk in the stock city camera |
| Space | Jump in walk mode |
| F | Use whatever the floating key cap points at in the Pied Piper office |
| P | Start or stop the passenger ride from inside the aircraft |
| F8 | Reset the plot, including the office event |
| F9 | Switch between walk, fly and orbit |

## Sources and licences

The new interiors are original designs inspired by *The Stanley Parable*, *Portal*, *Control*, *The Matrix*, *Cyberpunk: Edgerunners* and the Backrooms. The signs and terminal graphics in `levels.png`, the apartment panorama in `moonrise.png` and `neon-district.png`, and the flight backdrop in `skyline.png` are original artwork generated for the fixed-function renderer. The concourse uses original procedurally generated marble in `onyx.png` and a tiled glyph sheet in `stream.png`. The lettering uses DejaVu Sans and DejaVu Sans Mono. The wallpaper, panel seams, concrete and fluorescent ceiling patterns are generated in code.

The tower shells use original OpenGL geometry. Architectural references include the [National September 11 Memorial & Museum’s World Trade Center history](https://www.911memorial.org/learn/resources/world-trade-center-history), [behind-the-scenes footage of the set for *The Platform*](https://www.youtube.com/watch?v=pqVz1A9ZKoU), [Jeff Beck’s Scranton set drawings](https://www.officetally.com/the-office-blueprints), [RoomSketcher’s floor plan](https://www.roomsketcher.com/blog/american-the-office-floor-plan/), and [photos of the official *Office Experience* recreation](https://www.timeout.com/chicago/news/take-a-look-inside-of-the-office-experience-pop-up-in-chicago-101421).

The Pied Piper headquarters is a fan recreation inspired by HBO's *Silicon Valley*, whose names and logo belong to their owners. The models, mural, screens and *The Last Build* event are our own work. Its two 1024 × 1024 atlases, `pied-piper-materials.png` and `pied-piper-screens.png`, were generated by our own script (procedural noise for concrete, timber, brick and fabric; drawn graphics for screens and prints) using Liberation Sans, Liberation Mono, Liberation Serif and [Comic Neue](https://github.com/crozynski/comicneue). The raised lettering uses tessellated [Exo 2](https://github.com/google/fonts/tree/main/ofl/exo2) outlines, with its [licence](assets/exo2-OFL.txt) included. `panoramas.png` packs `moonrise.png`, `neon-district.png` and `skyline.png` into one texture to stay within the limit of 16; the three originals are kept as sources.

How the office is built (`src/hq/`, `src/models/`):

| Part | Job |
|---|---|
| `models/` | One prop or furniture family per file, built from the shape kit in `hq/Mesh` |
| `hq/Layout` | Positions shared by rendering, collision, interactions and the tower façade |
| `hq/rooms/` | Furnishes each room |
| `hq/LightBaker` | Bakes five light channels at start-up: shadows through a voxel grid, two bounces, contact occlusion |
| `hq/Mood` | Colours the channels by time of day and event |
| `hq/Renderer` | Display lists, three levels of detail within a vertex budget, reflections, sunlight, glass |
| `hq/Screens`, `hq/Story` | Live monitors; interactions and The Last Build |

The Scranton mesh in `assets/scranton-floor.txt` was converted from the supplied `dunder.skp`, credited in its metadata to “d man”. It contains the office set and the five office chairs placed in the parent scene. We scaled the set to fit beside the stairs and simplified furniture for the city’s vertex budget. We rebuilt the perimeter walls, fitted the doors to wider openings and finished two single-user restrooms off the kitchen. The doors stay open for the walkthrough. The ceiling and ceramic tile textures are generated in code. The `scranton-model-*` textures come from the supplied file, including its screen wallpaper, reception artwork, wall signs, vending-machine fronts, carpet and wood grain. The supplied file includes no separate licence statement.
