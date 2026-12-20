# Pirate Life

An offline Pebble watchface that sails a new voyage every hour. The pirate ship carries a skull and crossbones on its mainsail, a stern lantern, seven gun ports and a fluttering pennant. The upper sky shows a 12-hour clock with AM or PM, the weekday and date. Below the waterline are your battery gauge, current encounter and saved doubloons.

**[Download Pirate Life for Pebble (.pbw)](https://github.com/TheLambeosaurus/pebble-pirate-life/releases/latest/download/pebble-pirate-life.pbw)** · [All releases](https://github.com/TheLambeosaurus/pebble-pirate-life/releases)

<p align="center">
  <img src="docs/pirate-life.gif" width="300" alt="The crew battles a rival ship, faces a kraken and collects treasure.">
</p>

Highlights from three wrist-flick encounters at sunset. The coin counter carries over from one encounter to the next. Captured on the Pebble Time 2 emulator.

| Open sea | Broadside | Kraken | Treasure |
| --- | --- | --- | --- |
| ![Sunset](docs/screenshots/open-sea.png) | ![Cannon battle](docs/screenshots/broadside.png) | ![Kraken](docs/screenshots/kraken.png) | ![Treasure chest](docs/screenshots/treasure.png) |

## The voyage

* From :00 to :12 the crew sails the open sea.
* At :13 and :22 the crew faces a rival ship and the kraken. Their order changes each hour.
* At :32 the lookout spots a palm island with a marked flag.
* At :45 the crew opens the treasure chest. At :55 they return to sea.

Flick your wrist to trigger a bonus encounter. Complete a broadside for one doubloon, face the kraken for two or open the chest for three. After about 12 seconds the crew banks your coins on the watch. Four seconds later the regular voyage resumes. The three-digit counter wraps after 999.

The sky follows local clock hours. Dawn starts at 5 am, daylight at 8 am, sunset at 5 pm and night at 8 pm. The watchface needs no phone data or location permissions. It animates for four seconds each minute above 20% battery. Quiet Time suppresses new animations and encounters. Notifications pause the scene.

## Install and develop

Open the downloaded .pbw file on a phone with the Pebble app, or use the Pebble SDK.

```sh
pebble build
pebble install --emulator chalk
pebble emu-tap --emulator chalk
pebble screenshot --emulator chalk --scale 4 --no-open preview.png
```

Built for aplite, basalt, chalk, diorite, emery, flint and gabbro. The graphics use custom pixel lettering and drawing primitives. The original round and rectangular layouts scale to the higher-resolution models.

The sunset screenshots use a time override. To preview a specific hour and minute, build with the override below. Run a plain build afterwards to restore the watch clock.

```sh
PIRATE_DEBUG="DEBUG_HOUR=18 DEBUG_MIN=7" pebble build
pebble build
```

Run the host-side schedule test to check all 1,440 minute states.

```sh
cc -Wall -Wextra -Werror test/voyage.c -o /tmp/pirate-test && /tmp/pirate-test
```
