### Pixel Fiddler, aka Fiddle
is a game development library written in C. The project is made up of three major modules, with each module depending on the one before it.

- CORE
  - This is the core functionality of Fiddle, including the engine code and component definitions required to create Fiddle Objects.
  - Use this if you want to write your own structures and implementations of renderers and updaters
- FOUNDATION
  - This is one level of abstraction above the core. This module provides definitions of standard renderers and renderable states, as well as other conveniences.
  - Use this if you don't need fine-grain control of the engine but want to create some advanced objects
- CONTENT 
  - This is the highest level of abstraction.
  - Use this when making something that doesn't require any specific knowledge of the engine.
