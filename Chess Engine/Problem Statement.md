<div class="flex flex-col h-full"><div class="px-4 sm:px-6 pt-5 sm:pt-6 pb-4 sm:pb-5 border-b border-border/40 shrink-0"><div class="flex items-start justify-between gap-3 mb-1"><h1 class="text-2xl sm:text-3xl font-semibold leading-snug tracking-tight text-foreground">Chess Engine</h1><div class="shrink-0 pt-0.5 scale-120"><div class="inline-flex items-center rounded-md border transition-colors focus:outline-none focus:ring-2 focus:ring-ring focus:ring-offset-2 bg-rose-500/10 text-rose-400 border-rose-500/20 text-[11px] font-medium px-2 py-0.5">Hard</div></div></div></div><div class="flex-1 overflow-y-auto px-4 sm:px-6 py-5 pb-20"><div class="markdown-body"><p>Implement a fully rule-compliant chess game engine.</p>
<p>Implement a <code>Chess</code> class that supports the following commands (received line by line via the testbench):</p>
<table><thead><tr><th>Command</th><th>Description</th></tr></thead><tbody><tr><td><code>NEW</code></td><td>Start a fresh game. White moves first.</td></tr><tr><td><code>MOVE &lt;uci&gt;</code></td><td>Attempt a move in UCI notation (e.g. <code>e2e4</code>, <code>e1g1</code> for castling, <code>e7e8q</code> for promotion). Prints one of: <code>OK</code>, <code>ILLEGAL</code>, <code>CHECKMATE</code>, <code>STALEMATE</code>, or <code>DRAW</code>.</td></tr><tr><td><code>PRINT</code></td><td>Print the board — rank 8 at the top, files a–h left to right. Uppercase = white, lowercase = black, <code>.</code> = empty.</td></tr><tr><td><code>MOVES &lt;sq&gt;</code></td><td>Print all legal destination squares for the piece at <code>&lt;sq&gt;</code>, space-separated and sorted (e.g. <code>e3 e4</code>).</td></tr><tr><td><code>STATUS</code></td><td>Print current game state: <code>WHITE_TO_MOVE</code>, <code>BLACK_TO_MOVE</code>, <code>CHECK</code>, <code>CHECKMATE</code>, <code>STALEMATE</code>, or <code>DRAW</code>.</td></tr><tr><td><code>HISTORY</code></td><td>Print each move played so far, one per line, in UCI notation.</td></tr></tbody></table>
<h2>Rules</h2>
<p>Implement <strong>all</strong> standard chess rules:</p>
<ul>
<li><strong>Castling</strong> (both kingside and queenside): not allowed while in check, through an attacked square, or if the king/rook has previously moved.</li>
<li><strong>En passant</strong>: only on the move immediately after a double pawn push.</li>
<li><strong>Pawn promotion</strong>: always promote to queen when the promotion piece is omitted. If specified (e.g. <code>e7e8n</code>), promote to the given piece (<code>q</code>=queen, <code>r</code>=rook, <code>b</code>=bishop, <code>n</code>=knight).</li>
<li><strong>Fifty-move draw rule</strong>: 100 half-moves without a pawn move or capture = <code>DRAW</code>.</li>
<li>A move is <strong>illegal</strong> if it leaves the moving side's king in check.</li>
</ul>
<h2>Example</h2>
<pre><code>NEW
MOVE e2e4   → OK
MOVE e7e5   → OK
MOVE f1c4   → OK
MOVE b8c6   → OK
MOVE d1h5   → OK
MOVE a7a6   → OK
MOVE h5f7   → CHECKMATE
STATUS      → CHECKMATE
PRINT       →
  rnbqkb.r
  pppp.Qpp
  ..n.....
  ....p...
  ..B.P...
  ........
  PPPP.PPP
  RNB.K.NR
</code></pre>
<h2>Constraints</h2>
<ul>
<li>At most 500 moves per game</li>
<li><code>MOVES</code> and <code>STATUS</code> may be called at any time, including mid-game</li>
<li>A <code>NEW</code> command resets the game entirely</li>
</ul></div></div></div>
