Simple and no BS Tetris in C++ using OpenGL, SDL and [nlohmann/json](https://github.com/nlohmann/json) for data saving

Inspired by [this extension which isn't updated anymore and freezes/crashes your browser](https://addons.mozilla.org/en-US/firefox/addon/tetrys-port/)

## Controls
- W: rotate piece
- A: move to the left
- S: move under
- D: move to the right
- Space: hard drop

## Features:
- Pieces kick into walls (i.e. rotate a vertical I-piece at the left-most column and it will rotate correctly and offset to the right to fit horizontally inside the boundaries)
- Current score, high score, current grid and current piece saved in a JSON file in the user data directory (SDL_GetPrefPath), %appdata% on Windows
- Pausing and restart buttons

## Lacking:
- Piece saving (I don't like this)
- Previews (aim assist in Tetris???)
- 7-bag randomization, instead, a random piece is chosen every time. Might add this though
- Difficulties
- The data file can easily be altered and passing bad data (i.e. negative row/column) will probably crash the game (vector subscript out of range)
- Data only saves on game exit, not during gameplay
- Q/E rotating, W rotates in one direction
