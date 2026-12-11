# 1945_Project

A vertical-scrolling arcade shoot 'em up written in C with raylib, inspired by the classic 1945

Architecture overview
The game is split into small modules with a single responsibility. Game objects never iterate each other directly; they register in central managers.
The code structure relied on managers. Since C lacks polymorphism and interfaces, I stored the pools' references using function pointers within a custom type. Naturally, the signatures of these pointed-to functions had to be generic—otherwise, I would have ended up back at the original problem—so I used these functions as wrappers for specific implementations, effectively serving as callbacks.
