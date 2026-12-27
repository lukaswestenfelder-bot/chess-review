# Chess Game Review

Enter a chess.com username, pick a game, and get a full review: every move graded (brilliant, great, best, excellent, good, book, inaccuracy, mistake, miss, blunder), accuracy, estimated game rating, phase grades, an evaluation graph and bar, best-move arrows and a retry mode. Also: rated puzzles, an advanced panel that explains each grade, arrows and square highlights drawn with the right mouse button, 19 piece sets, board and background themes, practice on your own mistakes, mistake patterns across your games, and an openings trainer (26 openings, 139 lines, spaced repetition).

Everything runs in your browser. Games come from chess.com's public API, puzzles from Lichess; Leela picks the better move and Stockfish 19 checks it and does the grading, both compiled to WebAssembly.

## How the better move is picked
- `leela-elite.1.bin` and `leela-elite.2.bin` hold a Leela network trained on strong human games. It suggests natural, positional moves, and a suggestion is only used if Stockfish says it costs at most 3% of the winning chances. Forced mates are never replaced.
- `maia-1100.bin` to `maia-1900.bin` are Leela networks trained on players of each level. They estimate how many players near your rating would find the better move.
- Settings can switch back to Stockfish's own first choice.

## Accuracy score
chess.com keeps its formula private. The one here was fitted to the accuracy chess.com published for 174 real games (348 scores, players rated 150 to 1340, public API). In that data about 77% of scores land within 5 points and 96% within 10.

## Puzzles from your own games
Mistakes found by a review or by "Find my patterns" become puzzles, and come back after 1, 3, 7, 21 and 60 days once solved. A move that is as good as the answer is never marked wrong, because Stockfish checks it first.

## Credits
- Engine: [Stockfish](https://stockfishchess.org) 19 (GPLv3), using the unmodified lite single-threaded build of [stockfish.js](https://github.com/nmrugg/stockfish.js) 19.0.2 (source and build scripts there; licence in `stockfish-LICENSE.txt`). If it can't start, an older build of Stockfish is used.
- Networks: [Elite Leela 128x10](https://github.com/CallOn84/LeelaNets) by CallOn84 and [Maia](https://github.com/CSSLab/maia-chess) by CSSLab, both GPLv3, converted to 8-bit weights for the browser. The small program that runs them (`nn.c`) and the converter (`conv.py`) were written for this site.
- Puzzles: the [Lichess puzzle database](https://database.lichess.org/#puzzles) (CC0).
- Move generation: [chess.js](https://github.com/jhlywa/chess.js) (BSD-2).
- Piece sets, collected by [Lichess](https://github.com/lichess-org/lila/blob/master/COPYING.md):
  - Tournament: Armando Hernandez Marroquin, flat version made for this site, GPLv2+
  - Classic: Colin M.L. Burnett, GPLv2+
  - Staunty: sadsnake1, CC BY-NC-SA 4.0
  - Maestro: sadsnake1, CC BY-NC-SA 4.0
  - Gioco: sadsnake1, CC BY-NC-SA 4.0
  - Cooke: fejfar, CC BY-NC-SA 4.0
  - Tatiana: sadsnake1, CC BY-NC-SA 4.0
  - Fresca: sadsnake1, CC BY-NC-SA 4.0
  - Celtic: Maurizio Monge, MIT
  - Fantasy: Maurizio Monge, MIT
  - Papercut: Nikolay Anzarov, CC BY 4.0
  - Caliente: avi, CC BY-NC-SA 4.0
  - California: Jerry S., CC BY-NC-SA 4.0
  - Cardinal: sadsnake1, CC BY-NC-SA 4.0
  - Dubrovny: sadsnake1, CC BY-NC-SA 4.0
  - Toybox: RhosGFX, CC0
  - Merida: Armando Hernandez Marroquin, GPLv2+
  - Totoy: Kosal Sen, CC BY 4.0
  - Pixel: therealqtpi, AGPLv3+
  - Sets marked CC BY-NC-SA may only be used non-commercially.
- Opening names: [lichess-org/chess-openings](https://github.com/lichess-org/chess-openings) (CC0).

Not affiliated with chess.com. Its own review uses its own engine settings and a private accuracy formula, so numbers still differ a little.
