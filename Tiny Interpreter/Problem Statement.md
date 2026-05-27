<div class="flex flex-col h-full"><div class="px-4 sm:px-6 pt-5 sm:pt-6 pb-4 sm:pb-5 border-b border-border/40 shrink-0"><div class="flex items-start justify-between gap-3 mb-1"><h1 class="text-2xl sm:text-3xl font-semibold leading-snug tracking-tight text-foreground">Tiny Interpreter</h1><div class="shrink-0 pt-0.5 scale-120"><div class="inline-flex items-center rounded-md border transition-colors focus:outline-none focus:ring-2 focus:ring-ring focus:ring-offset-2 bg-violet-500/10 text-violet-400 border-violet-500/20 text-[11px] font-medium px-2 py-0.5">Expert</div></div></div></div><div class="flex-1 overflow-y-auto px-4 sm:px-6 py-5 pb-20"><div class="markdown-body"><p>Implement an interpreter for a small imperative language. Given a source program as a string, execute it and return all output produced by <code>print()</code> calls, separated by newlines.</p>
<h2>Language Reference</h2>
<h3>Values</h3>
<p>All values are <strong>integers</strong> (64-bit signed). Boolean results are <code>1</code> (true) or <code>0</code> (false).</p>
<h3>Statements</h3>
<table><thead><tr><th>Syntax</th><th>Description</th></tr></thead><tbody><tr><td><code>x = expr</code></td><td>Assign a variable</td></tr><tr><td><code>print(expr)</code></td><td>Print a value (one per line)</td></tr><tr><td><code>return expr</code></td><td>Return from a function</td></tr><tr><td><code>if cond:</code> / <code>elif cond:</code> / <code>else:</code></td><td>Conditional</td></tr><tr><td><code>while cond:</code></td><td>Loop</td></tr><tr><td><code>def name(p1, p2):</code></td><td>Define a function</td></tr></tbody></table>
<p>Blocks are <strong>indentation-delimited</strong> (4 spaces per level).</p>
<h3>Expressions</h3>
<table><thead><tr><th>Feature</th><th>Operators</th></tr></thead><tbody><tr><td>Arithmetic</td><td><code>+</code> <code>-</code> <code>*</code> <code>/</code> <code>%</code> (integer division)</td></tr><tr><td>Comparison</td><td><code>==</code> <code>!=</code> <code>&lt;</code> <code>&lt;=</code> <code>&gt;</code> <code>&gt;=</code></td></tr><tr><td>Boolean</td><td><code>and</code> <code>or</code> <code>not</code></td></tr><tr><td>Grouping</td><td><code>( expr )</code></td></tr><tr><td>Call</td><td><code>name(arg1, arg2)</code></td></tr></tbody></table>
<p>Operator precedence (low → high): <code>or</code> → <code>and</code> → <code>not</code> → comparisons → <code>+</code>/<code>-</code> → <code>*</code>/<code>/</code>/<code>%</code> → unary <code>-</code>.</p>
<h3>Scoping</h3>
<p>Top-level variables are global. Functions have their own local scope; they can <strong>read</strong> globals but assignments always go into the local scope.</p>
<h2>Example</h2>
<pre><code>def factorial(n):
    if n &lt;= 1:
        return 1
    return n * factorial(n - 1)

print(factorial(5))   → 120
print(factorial(10))  → 3628800
</code></pre>
<h2>Constraints</h2>
<ul>
<li>Programs are well-formed (no syntax errors).</li>
<li>At most 2000 statements total.</li>
<li>Recursion depth ≤ 500.</li>
<li>All integer results fit in a 64-bit signed integer.</li>
</ul>
<h2>Notes</h2>
<p>A clean solution naturally decomposes into a <strong>Lexer</strong> (tokenisation + indentation), a <strong>Parser</strong> (recursive descent → AST), and an <strong>Interpreter</strong> (AST walker). Feel free to use as many files as you need.</p></div></div></div>