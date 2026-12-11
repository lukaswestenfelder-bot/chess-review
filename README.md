# Chess Game Review

Enter a chess.com username, pick a game, and get a full review: every move graded (brilliant, great, best, excellent, good, book, inaccuracy, mistake, miss, blunder), accuracy, estimated game rating, phase grades, an evaluation graph and bar, best-move arrows and a retry mode.

Everything runs in your browser. Games come from chess.com's public API; analysis uses Stockfish compiled to WebAssembly.

## Credits
- Engine: [Stockfish](https://stockfishchess.org) (GPLv3), via niklasf's stockfish.js build.
- Move generation: [chess.js](https://github.com/jhlywa/chess.js) (BSD-2).
- Pieces: cburnett (GPLv2+), as used by lichess.
- Opening names: [lichess-org/chess-openings](https://github.com/lichess-org/chess-openings) (CC0).

Not affiliated with chess.com. Its own review uses a newer engine and a private accuracy formula, so numbers differ a little.
