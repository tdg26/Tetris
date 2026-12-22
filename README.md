Simple and no BS Tetris in C++ using OpenGL, SDL and [nlohmann/json](https://github.com/nlohmann/json) for data saving

Inspired by [this extension which isn't updated anymore and freezes/crashes your browser](https://addons.mozilla.org/en-US/firefox/addon/tetrys-port/)

<img width="400" height="965" alt="tetris_cropped" src="https://github.com/user-attachments/assets/382e590b-319d-4d60-895f-65325e0c6579" />

## Controls
- W: rotate piece
- A: move to the left
- S: move under
- D: move to the right
- Space: hard drop

## Features
- Pieces kick into walls (i.e. rotate a vertical I-piece at the left-most column and it will rotate correctly and offset to the right to fit horizontally inside the boundaries)
- Current score, high score, current grid and current piece saved in a JSON file in the user data directory (SDL_GetPrefPath), %appdata% on Windows
- Pausing and restart buttons

## Lacking
- Piece saving (I don't like this)
- Previews (aim assist in Tetris???)
- Difficulties
- Data only saves on game exit, not during gameplay
- Q/E rotating, W rotates in one direction
