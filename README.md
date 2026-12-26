# Description

A Python package to convert DSL into HTML, written in modern C++.

The part that parses DSL into a DOM tree comes from [GoldenDict-ng](https://github.com/xiaoyifang/goldendict-ng/blob/staged/src/dict/dsl_details.cc), and I have made a number of changes:
- Use 8-bit `std::string` throughout.
- Use standard library equivalents of Qt classes/functions.
- Use functional programming wherever appropriate.
- Some tags are ignored.
And some other adjustments.

The part that converts the DOM tree into HTML is written by me, under influence from both [pyglossary](https://github.com/ilius/pyglossary) and GoldenDict-ng. Any bug here is mine :)

# Installation

```bash
pip install dsl2html
```

# Building

```bash
python3 setup.py build
```

Needless to say, you should have the development package of Python installed. Nothing other than `Python.h` is needed. Your compiler should support C++11, though.

# Usage

```python
>>> import dsl
>>> dsl.to_html(''' [m0][b]com·mu·ta·tor[/b] [p]7[/p] {{id=000008943}} [c rosybrown]\[[/c][c darkslategray][b]commutator[/b][/c] [c darkslategray][b]commutators[/b][/c][c rosybrown]\][/c] [p]BrE[/p] [c darkgray] [/c][c darkcyan]\[ˈkɒmjuteɪtə(r)\][/c] [s]z_commutator__gb_1.wav[/s] [p]NAmE[/p] [c darkgray] [/c][c darkcyan]\[ˈkɑːmjuteɪtər\][/c] [s]z_commutator__us_1.wav[/s] [c orange] noun[/c] [c darkgray] ([/c][c green]physics[/c][c darkgray])[/c]
...  [m1][c darkmagenta][b]1.[/b][/c] {{d}}a device that connects a motor to the electricity supply{{/d}}
...  [m1][c darkmagenta][b]2.[/b][/c] {{d}}a device for changing the direction in which electricity flows{{/d}}''', '/static/', '/lookup/', stylesheet=None)
(' <div class="dsl-m0"><b class="dsl-b">com·mu·ta·tor</b> <span class="dsl-p">7</span>  <span class="dsl-c" style="--dsl-color: rosybrown;">[</span><span class="dsl-c" style="--dsl-color: darkslategray;"><b class="dsl-b">commutator</b></span> <span class="dsl-c" style="--dsl-color: darkslategray;"><b class="dsl-b">commutators</b></span><span class="dsl-c" style="--dsl-color: rosybrown;">]</span> <span class="dsl-p">BrE</span> <span class="dsl-c" style="--dsl-color: darkgray;"> </span><span class="dsl-c" style="--dsl-color: darkcyan;">[ˈkɒmjuteɪtə(r)]</span> <audio class="dsl-s" controls autoplay src="/static/z_commutator__gb_1.wav">z_commutator__gb_1.wav</audio> <span class="dsl-p">NAmE</span> <span class="dsl-c" style="--dsl-color: darkgray;"> </span><span class="dsl-c" style="--dsl-color: darkcyan;">[ˈkɑːmjuteɪtər]</span> <audio class="dsl-s" controls src="/static/z_commutator__us_1.wav">z_commutator__us_1.wav</audio> <span class="dsl-c" style="--dsl-color: orange;"> noun</span> <span class="dsl-c" style="--dsl-color: darkgray;"> (</span><span class="dsl-c" style="--dsl-color: green;">physics</span><span class="dsl-c" style="--dsl-color: darkgray;">)</span> </div><div class="dsl-m1"><span class="dsl-c" style="--dsl-color: darkmagenta;"><b class="dsl-b">1.</b></span> a device that connects a motor to the electricity supply </div><div class="dsl-m1"><span class="dsl-c" style="--dsl-color: darkmagenta;"><b class="dsl-b">2.</b></span> a device for changing the direction in which electricity flows</div>', ['z_commutator__gb_1.wav', 'z_commutator__us_1.wav'])
```

The module has only one function: `to_html(dsl, base_url_static_files, base_url_lookup, stylesheet=dsl.DEFAULT_STYLESHEET)`. It takes the DSL string, the base URLs for static files and lookup (with trailing slashes), and an optional stylesheet, and returns a tuple of two elements: the HTML string and a list of media file names.

# Styling

Each DSL tag is given the class `dsl-` + tag name, e.g. `[p]` becomes `<span class="dsl-p">` and `[m1]` becomes `<div class="dsl-m1">`. `[']` shares `dsl-u` with `[u]`, and `<<links>>` share `dsl-ref` with `[ref]`.

The stylesheet is embedded in a `<style>` element at the start of the returned HTML. By default this is `dsl.DEFAULT_STYLESHEET`. To customise it:

```python
# Extend the default
dsl.to_html(text, '/static/', '/lookup/', dsl.DEFAULT_STYLESHEET + '.dsl-ex { color: teal; }')

# Replace it altogether
dsl.to_html(text, '/static/', '/lookup/', '.dsl-p { font-variant: small-caps; }')

# Embed nothing, and include a stylesheet in the page yourself
dsl.to_html(text, '/static/', '/lookup/', None)
```

The last is preferable when many entries are shown on one page, as the stylesheet need not be repeated. Note that an embedded stylesheet applies to the whole page, not only to the entry it comes with.

The colour in `[c some_colour]` is passed to the stylesheet as the CSS variable `--dsl-color`, so a stylesheet that replaces the default needs a rule such as `.dsl-c { --dsl-color: darkgreen; color: var(--dsl-color); }` to show colours.
