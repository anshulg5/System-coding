<div class="flex flex-col h-full"><div class="px-4 sm:px-6 pt-5 sm:pt-6 pb-4 sm:pb-5 border-b border-border/40 shrink-0"><div class="flex items-start justify-between gap-3 mb-1"><h1 class="text-2xl sm:text-3xl font-semibold leading-snug tracking-tight text-foreground">Virtual File System</h1><div class="shrink-0 pt-0.5 scale-120"><div class="inline-flex items-center rounded-md border transition-colors focus:outline-none focus:ring-2 focus:ring-ring focus:ring-offset-2 bg-rose-500/10 text-rose-400 border-rose-500/20 text-[11px] font-medium px-2 py-0.5">Hard</div></div></div></div><div class="flex-1 overflow-y-auto px-4 sm:px-6 py-5 pb-20"><div class="markdown-body"><p>Implement an in-memory filesystem that supports the following commands.</p>
<p>All paths are <strong>absolute</strong> (start with <code>/</code>). The root directory <code>/</code> always exists. Path components contain only lowercase letters, digits, <code>.</code>, <code>-</code>, and <code>_</code>.</p>
<h2>Commands</h2>
<table><thead><tr><th>Command</th><th>Description</th></tr></thead><tbody><tr><td><code>MKDIR path</code></td><td>Create a directory. Parent must exist.</td></tr><tr><td><code>TOUCH path</code></td><td>Create an empty file. Parent must exist.</td></tr><tr><td><code>WRITE path content</code></td><td>Write content to a file (creates it if absent; content is everything after the path).</td></tr><tr><td><code>READ path</code></td><td>Print the file's content.</td></tr><tr><td><code>LS path</code></td><td>List entries in a directory, one per line, sorted. Directories are suffixed with <code>/</code>.</td></tr><tr><td><code>RM path</code></td><td>Remove a file or an empty directory.</td></tr><tr><td><code>RM -r path</code></td><td>Remove a file or directory recursively.</td></tr><tr><td><code>MV src dst</code></td><td>Move/rename a node. <code>dst</code> must not already exist; its parent must exist.</td></tr><tr><td><code>CP src dst</code></td><td>Deep-copy a node to <code>dst</code>. <code>dst</code> must not already exist; its parent must exist.</td></tr><tr><td><code>FIND path name</code></td><td>Print all paths under <code>path</code> whose final component equals <code>name</code>, sorted.</td></tr></tbody></table>
<h2>Output</h2>
<p>Commands that succeed silently (<code>MKDIR</code>, <code>TOUCH</code>, <code>WRITE</code>, <code>RM</code>, <code>MV</code>, <code>CP</code>) produce no output.</p>
<p>On failure, print <code>ERROR: &lt;reason&gt;</code> where reason is one of:</p>
<table><thead><tr><th>Reason</th><th>When</th></tr></thead><tbody><tr><td><code>not found</code></td><td>Path or parent doesn't exist</td></tr><tr><td><code>already exists</code></td><td>Target path already exists</td></tr><tr><td><code>not a directory</code></td><td>Expected a directory, got a file</td></tr><tr><td><code>is a directory</code></td><td>Expected a file, got a directory</td></tr><tr><td><code>not empty</code></td><td><code>RM</code> on a non-empty directory without <code>-r</code></td></tr></tbody></table>
<h2>Example</h2>
<pre><code>MKDIR /home
MKDIR /home/user
WRITE /home/user/notes.txt hello world
READ /home/user/notes.txt     → hello world
LS /home                      → user/
LS /home/user                 → notes.txt
RM /home                      → ERROR: not empty
RM -r /home
LS /                          → (empty)
</code></pre>
<h2>Notes</h2>
<p>This problem is open-ended by design. A clean solution will likely decompose into separate structures for nodes, path resolution, and the filesystem operations — feel free to use as many files as you need.</p></div></div></div>
