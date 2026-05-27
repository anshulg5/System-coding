<div class="flex flex-col h-full"><div class="px-4 sm:px-6 pt-5 sm:pt-6 pb-4 sm:pb-5 border-b border-border/40 shrink-0"><div class="flex items-start justify-between gap-3 mb-1"><h1 class="text-2xl sm:text-3xl font-semibold leading-snug tracking-tight text-foreground">Mini Redis</h1><div class="shrink-0 pt-0.5 scale-120"><div class="inline-flex items-center rounded-md border transition-colors focus:outline-none focus:ring-2 focus:ring-ring focus:ring-offset-2 bg-rose-500/10 text-rose-400 border-rose-500/20 text-[11px] font-medium px-2 py-0.5">Hard</div></div></div></div><div class="flex-1 overflow-y-auto px-4 sm:px-6 py-5 pb-20"><div class="markdown-body"><p>Implement a <strong>Mini Redis</strong> server that listens for real TCP connections and speaks the <strong>RESP (Redis Serialization Protocol)</strong>.</p>
<p>Your server must accept connections on a port passed as <code>argv[1]</code> and handle one client at a time. The testbench connects to it like a real Redis client and verifies responses.</p>
<h2>Protocol</h2>
<p>Clients send commands as <strong>RESP arrays</strong> (e.g. <code>*3\r\n$3\r\nSET\r\n$3\r\nfoo\r\n$3\r\nbar\r\n</code>). Your server must respond with the appropriate RESP type.</p>
<h2>RESP — Redis Serialization Protocol</h2>
<p>RESP is a simple line-oriented text protocol. Every value begins with a single-byte <strong>type prefix</strong> followed by a <code>\r\n</code> terminator.</p>
<h3>Data types</h3>
<table><thead><tr><th>Prefix</th><th>Type</th><th>Example wire bytes</th><th>Meaning</th></tr></thead><tbody><tr><td><code>+</code></td><td>Simple string</td><td><code>+OK\r\n</code></td><td>Short status reply</td></tr><tr><td><code>-</code></td><td>Error</td><td><code>-ERR unknown command\r\n</code></td><td>Error message</td></tr><tr><td><code>:</code></td><td>Integer</td><td><code>:42\r\n</code></td><td>Signed 64-bit integer</td></tr><tr><td><code>$</code></td><td>Bulk string</td><td><code>$5\r\nhello\r\n</code></td><td>Arbitrary binary string</td></tr><tr><td><code>*</code></td><td>Array</td><td><code>*2\r\n:1\r\n:2\r\n</code></td><td>Ordered list of RESP values</td></tr></tbody></table>
<p><strong>Nil bulk string</strong> — a missing value (e.g. <code>GET</code> on a nonexistent key) is encoded as <code>$-1\r\n</code>, not as an empty string.</p>
<p><strong>Nil array</strong> — an absent array is <code>*-1\r\n</code>.</p>
<h3>How commands are sent</h3>
<p>Every command arrives as a RESP array of bulk strings. <code>SET foo bar</code> on the wire looks like:</p>
<pre><code>*3\r\n        ← array of 3 elements
$3\r\n        ← bulk string of length 3
SET\r\n
$3\r\n        ← bulk string of length 3
foo\r\n
$3\r\n        ← bulk string of length 3
bar\r\n
</code></pre>
<p>Command names are <strong>case-insensitive</strong> (<code>set</code>, <code>SET</code>, and <code>SeT</code> are all valid).</p>
<h3>How to respond</h3>
<p>Match the return type shown in the command tables below:</p>
<ul>
<li><strong><code>+OK</code></strong> → simple string: <code>+OK\r\n</code></li>
<li><strong>Integer</strong> → <code>:n\r\n</code> (e.g. <code>DEL</code> returns the count of deleted keys)</li>
<li><strong>Bulk string</strong> → <code>$&lt;len&gt;\r\n&lt;data&gt;\r\n</code>, or <code>$-1\r\n</code> for nil</li>
<li><strong>Array</strong> → <code>*&lt;count&gt;\r\n</code> followed by one RESP value per element</li>
<li><strong>Error</strong> → <code>-&lt;message&gt;\r\n</code></li>
</ul>
<h3>Parsing tips</h3>
<ol>
<li>Read until <code>\r\n</code> to get a line; the first byte is the type prefix.</li>
<li>For <code>$</code> (bulk string): the line gives the byte count, then read exactly that many bytes plus a trailing <code>\r\n</code>.</li>
<li>For <code>*</code> (array): the line gives the element count, then read that many RESP values recursively.</li>
</ol>
<h2>Commands to implement</h2>
<h3>Generic</h3>
<table><thead><tr><th>Command</th><th>Returns</th></tr></thead><tbody><tr><td><code>PING [msg]</code></td><td><code>+PONG</code> or the message as bulk string</td></tr><tr><td><code>DEL key [key…]</code></td><td>Integer: count of deleted keys</td></tr><tr><td><code>EXISTS key [key…]</code></td><td>Integer: count of existing keys</td></tr><tr><td><code>TYPE key</code></td><td>Simple string: <code>string</code>, <code>list</code>, <code>set</code>, or <code>none</code></td></tr><tr><td><code>EXPIRE key seconds</code></td><td><code>1</code> if set, <code>0</code> if key not found</td></tr><tr><td><code>TTL key</code></td><td>Seconds remaining; <code>-1</code> if no expiry; <code>-2</code> if key not found</td></tr><tr><td><code>DEBUG TICK n</code></td><td><code>+OK</code> — advance the internal clock by <code>n</code> seconds (for TTL testing)</td></tr></tbody></table>
<h3>Strings</h3>
<table><thead><tr><th>Command</th><th>Returns</th></tr></thead><tbody><tr><td><code>SET key value [EX seconds]</code></td><td><code>+OK</code></td></tr><tr><td><code>GET key</code></td><td>Bulk string or nil</td></tr><tr><td><code>INCR key</code></td><td>Integer (create as 0 then increment if missing)</td></tr></tbody></table>
<h3>Lists</h3>
<table><thead><tr><th>Command</th><th>Returns</th></tr></thead><tbody><tr><td><code>LPUSH key val [val…]</code></td><td>Integer: new list length</td></tr><tr><td><code>RPUSH key val [val…]</code></td><td>Integer: new list length</td></tr><tr><td><code>LPOP key [count]</code></td><td>Bulk string, or array if count given</td></tr><tr><td><code>RPOP key [count]</code></td><td>Bulk string, or array if count given</td></tr><tr><td><code>LRANGE key start stop</code></td><td>Array</td></tr><tr><td><code>LLEN key</code></td><td>Integer</td></tr></tbody></table>
<h3>Sets</h3>
<table><thead><tr><th>Command</th><th>Returns</th></tr></thead><tbody><tr><td><code>SADD key member [member…]</code></td><td>Integer: added count</td></tr><tr><td><code>SREM key member [member…]</code></td><td>Integer: removed count</td></tr><tr><td><code>SMEMBERS key</code></td><td>Array (sorted for determinism)</td></tr><tr><td><code>SISMEMBER key member</code></td><td><code>1</code> or <code>0</code></td></tr><tr><td><code>SCARD key</code></td><td>Integer</td></tr></tbody></table>
<h2>Type errors</h2>
<p>If a command is used against a key of the wrong type, return:</p>
<pre><code>-WRONGTYPE Operation against a key holding the wrong kind of value
</code></pre>
<h2>Notes</h2>
<ul>
<li>Keys set with <code>EXPIRE</code> (or <code>SET ... EX</code>) expire based on the <strong>internal clock</strong>, which starts at 0 and is only advanced by <code>DEBUG TICK n</code>. Expired keys must not be returned by any command.</li>
<li><code>SMEMBERS</code> results must be <strong>sorted lexicographically</strong> for determinism.</li>
<li>Your server only needs to handle one connection at a time.</li>
</ul></div></div></div>
