# 1945_Project

A vertical-scrolling arcade shoot 'em up written in C with raylib, inspired by the classic 1945. Pilot a fighter plane over the sea, dodge enemy fire, collect perks and get the highest score you can.

Features
* Title screen with mouse-driven menu, game scene and game over screen
* Four enemy types: standard, double fire, zig-zag and kamikaze
* Three perks: extra life, speed boost and V-shaped (triple) fire
* Player energy bar, lives, temporary invincibility with blinking
* Scrolling sea background with randomly spawning islands
* Music per scene and sound effects with randomized pitch
* Object pooling for bullets, enemies and perks (no allocations during gameplay)

User guide
Controls
* Arrow keys	Move the plane
* Space	Shoot
* Mouse	Navigate the title menu
* Left click	Select Play game / Quit

Developer guidelines
Architecture overview
The game is split into small modules with a single responsibility. Game objects never iterate each other directly; they register in central managers.
The code structure relied on managers. Since C lacks polymorphism and interfaces, I stored references using function pointers within a custom type. Naturally, the signatures of these pointed-to functions had to be generic—otherwise, I would have ended up back at the original problem—so I used these functions as wrappers for specific implementations, effectively serving as callbacks.
