SpritePilot Platformer Tileset — 36 pixel-art tiles and props
https://spritepilot.com/free-game-assets

Grass and brick terrain, corners, wooden platforms, a ladder, crate and sign, plus animated side-view water and lava with matching deep fill.

LICENSE
CC0 1.0 (public domain): use these in any project, commercial or not,
change them and share them. No credit needed (a link to spritepilot.com is
always appreciated). See LICENSE.txt.

HOW THEY WERE MADE
Made for SpritePilot, pixel by pixel. None of it is traced or adapted from
anyone else's art.

WHAT'S INSIDE
  16px/ and 32px/    one PNG per asset: the frames side by side, left to right
  previews/          an animated GIF of each one at 4x size, plus a still PNG
  platformer-pack.json the frame size, frame count and speed of every file

  Grass top-left   1 frames   4 fps  static      grass-top-left-16px_strip1.png, grass-top-left-32px_strip1.png
  Grass top        1 frames   4 fps  static      grass-top-16px_strip1.png, grass-top-32px_strip1.png
  Grass top-right  1 frames   4 fps  static      grass-top-right-16px_strip1.png, grass-top-right-32px_strip1.png
  Grass left       1 frames   4 fps  static      grass-left-16px_strip1.png, grass-left-32px_strip1.png
  Grass center     1 frames   4 fps  static      grass-center-16px_strip1.png, grass-center-32px_strip1.png
  Grass right      1 frames   4 fps  static      grass-right-16px_strip1.png, grass-right-32px_strip1.png
  Grass bottom-left  1 frames   4 fps  static      grass-bottom-left-16px_strip1.png, grass-bottom-left-32px_strip1.png
  Grass bottom     1 frames   4 fps  static      grass-bottom-16px_strip1.png, grass-bottom-32px_strip1.png
  Grass bottom-right  1 frames   4 fps  static      grass-bottom-right-16px_strip1.png, grass-bottom-right-32px_strip1.png
  Grass inner-tl   1 frames   4 fps  static      grass-inner-tl-16px_strip1.png, grass-inner-tl-32px_strip1.png
  Grass inner-tr   1 frames   4 fps  static      grass-inner-tr-16px_strip1.png, grass-inner-tr-32px_strip1.png
  Grass inner-bl   1 frames   4 fps  static      grass-inner-bl-16px_strip1.png, grass-inner-bl-32px_strip1.png
  Grass inner-br   1 frames   4 fps  static      grass-inner-br-16px_strip1.png, grass-inner-br-32px_strip1.png
  Brick top-left   1 frames   4 fps  static      brick-top-left-16px_strip1.png, brick-top-left-32px_strip1.png
  Brick top        1 frames   4 fps  static      brick-top-16px_strip1.png, brick-top-32px_strip1.png
  Brick top-right  1 frames   4 fps  static      brick-top-right-16px_strip1.png, brick-top-right-32px_strip1.png
  Brick left       1 frames   4 fps  static      brick-left-16px_strip1.png, brick-left-32px_strip1.png
  Brick center     1 frames   4 fps  static      brick-center-16px_strip1.png, brick-center-32px_strip1.png
  Brick right      1 frames   4 fps  static      brick-right-16px_strip1.png, brick-right-32px_strip1.png
  Brick bottom-left  1 frames   4 fps  static      brick-bottom-left-16px_strip1.png, brick-bottom-left-32px_strip1.png
  Brick bottom     1 frames   4 fps  static      brick-bottom-16px_strip1.png, brick-bottom-32px_strip1.png
  Brick bottom-right  1 frames   4 fps  static      brick-bottom-right-16px_strip1.png, brick-bottom-right-32px_strip1.png
  Brick inner-tl   1 frames   4 fps  static      brick-inner-tl-16px_strip1.png, brick-inner-tl-32px_strip1.png
  Brick inner-tr   1 frames   4 fps  static      brick-inner-tr-16px_strip1.png, brick-inner-tr-32px_strip1.png
  Brick inner-bl   1 frames   4 fps  static      brick-inner-bl-16px_strip1.png, brick-inner-bl-32px_strip1.png
  Brick inner-br   1 frames   4 fps  static      brick-inner-br-16px_strip1.png, brick-inner-br-32px_strip1.png
  Platform left    1 frames   4 fps  static      platform-left-16px_strip1.png, platform-left-32px_strip1.png
  Platform middle  1 frames   4 fps  static      platform-middle-16px_strip1.png, platform-middle-32px_strip1.png
  Platform right   1 frames   4 fps  static      platform-right-16px_strip1.png, platform-right-32px_strip1.png
  Wooden ladder    1 frames   4 fps  static      ladder-16px_strip1.png, ladder-32px_strip1.png
  Wooden crate     1 frames   4 fps  static      crate-16px_strip1.png, crate-32px_strip1.png
  Arrow sign       1 frames   4 fps  static      sign-16px_strip1.png, sign-32px_strip1.png
  Water surface    8 frames   8 fps  tiles       water-surface-16px_strip8.png, water-surface-32px_strip8.png
  Water deep fill  1 frames   4 fps  static      water-deep-16px_strip1.png, water-deep-32px_strip1.png
  Lava surface     8 frames   8 fps  tiles       lava-surface-16px_strip8.png, lava-surface-32px_strip8.png
  Lava deep fill   1 frames   4 fps  static      lava-deep-16px_strip1.png, lava-deep-32px_strip1.png

The speeds are what each one was timed for; change them to taste.
tileAxes in the JSON states the repeat direction: x = horizontal, y = vertical, xy = both. Surface liquids repeat only horizontally; put matching deep fill below. Terrain corners join their named neighbors; they are not all-direction repeating tiles. One-frame files are static; fps is unused. Platform and ladder behavior needs game collision/climbing logic.
Pixels are either fully opaque or fully transparent, so the art stays crisp
and never picks up dark fringes from blending.

USING A STRIP
The file name says how to slice it: grass-top-left-32px_strip1.png is 1 frames
of 32 x 32 pixels in one row. GameMaker reads the "_strip1" by itself.
  Godot 4   AnimatedSprite2D > SpriteFrames > Add Frames from Sprite Sheet,
            Horizontal = the frame count, Vertical = 1.
  Unity     Sprite Mode Multiple, Filter Mode Point (no filter), Compression
            None; Sprite Editor > Slice > Grid By Cell Size, 32 x 32.
  Phaser    this.load.spritesheet('grass-top-left', 'grass-top-left-32px_strip1.png',
              { frameWidth: 32, frameHeight: 32 })
  Anywhere  use nearest-neighbor ("point") filtering and scale by whole
            numbers (2x, 3x, 4x) so the pixels stay sharp.

Step-by-step guides:
  https://spritepilot.com/blog/godot-4-sprite-animation
  https://spritepilot.com/blog/unity-sprite-sheet-animation
  https://spritepilot.com/blog/phaser-sprite-sheets-and-atlases
Preview, re-time or convert any strip in your browser:
  https://spritepilot.com/sprite-player
