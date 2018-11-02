# Use tcp-tap with [KDbg](http://www.kdbg.org/)

[KDbg](http://www.kdbg.org/) is a very slim but well functioning and fast
GDB GUI, well suitable for all sorts of debugging, from deeply embedded to
high-end Linux multi-process multi-threaded user-land programs.

_With some help from `TCP-TAP` of course..._

## Powerful combination

What makes `KDbg` with `TCP-TAP` powerful is blending of two worlds,
GUI/TUI. I.e. "blend" how you prefer to work but without choosing one over
the other session wise, instead you have both. I.e. use the simplicity and
robustness of KDbg, yet allow precision control of `GDB` via a terminal.

Use GUI to quickly...

* browse the landscape, familiarize yourself with the issue you're
  debugging.
* set up break-/watch-points

When you have homed in to what/where you want to debug, switch to terminal
use for basically everything else. Some examples:

* [Debugging forks](https://sourceware.org/gdb/onlinedocs/gdb/Forks.html)
* [Stopping and Starting Multi-thread Programs](https://sourceware.org/gdb/onlinedocs/gdb/Thread-Stops.html#Thread-Stops)
* Controlling gdbserver using
  [`monitor`  commands](https://sourceware.org/gdb/onlinedocs/gdb/Server.html#index-monitor-commands_002c-for-gdbserver)
* Run your own GDB
  [Python scripts](https://sourceware.org/gdb/onlinedocs/gdb/Python.html)
  which a generalized GUI can't know about.

And much much
[more](https://sourceware.org/gdb/onlinedocs/gdb/Concept-Index.html#Concept-Index)
... .

_(This
[GDB cheet-sheet](https://www.cs.princeton.edu/courses/archive/fall16/cos432/hw2/gdb-refcard.pdf)
is btw your best friend...)_

### Why?

Because there is only _so_ much benefit & value a GUI can add, yet stay
versatile and unbloated. If you think about it, the ambition to add more/all
features to a GUI an `1:1` _"feature-mirror"_ to what `GDB` already can do, just
hidden somewhere in a menu instead. I.e. you'll spend time searching around
among menu's to find what you want to do, and by the time you've learned the
menu's, someone changes them.

**THIS IS LIPSTICK ON A PIG**

_Personal note: These reasons were actually the ones why I wrote `TCP-TAP`. I got
sick and tired of the hugely bloated, "monkey-see-monkey-do", fragile and
resource hogging `Eclipse`. `KDevelop` at the time got completely reworked and
got gompletely worth-less for X-debugging deeply embedded targets.
All alternatives where just even depressingly worse..._

Learn the commands you need, they will never change. Keyboard-interaction is
also much faster than menu-interaction (for small and detailed stuff i.e.).

## Install TCP-TAP

If you don't want to build and install from
[source](https://github.com/mambrus/tcp_tap), you can get pre-built
`Debian` packages from
[here](http://ambrus.se/~michael/public/RELEASE/).

Download and install architecture and version (usually the
latest version `TAG`) specific packages of the following:

* `liblog`
* `tcp-tap`

`TCP-TAP` is very low on dependencies and quite distribution tolerant, i.e.
the `Debian` packages should work for any/most `Debian` based distribution.

Install:

```bash
sudo dpkg -i liblog-<TAG>.deb tcp-tap-<TAG>.deb
```

Uninstall:

```bash
sudo dpkg -P liblog tcp-tap
```

## Do a test-run with dual consoles

This is an intermediate step which is good to familiarize yourself with the
secondary console, and to confirm that `TCP-TAP` works.

In a directory where you have a built program, first confirm that you can
debug it normally using `GDB`. This will reveal if you have GDB set-up
issues or if your code lacks symbols e.t.c.

Then just replace your `gdb` command with `gdb-tap` using the exact same
options you used before (what ever they where). Here's an example:

```
$ gdb-tap xb_pmoled
GNU gdb (Ubuntu 7.11.1-0ubuntu1~16.5) 7.11.1
Copyright (C) 2016 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.  Type "show copying"
and "show warranty" for details.
This GDB was configured as "x86_64-linux-gnu".
Type "show configuration" for configuration details.
For bug reporting instructions, please see:
<http://www.gnu.org/software/gdb/bugs/>.
Find the GDB manual and other documentation resources online at:
<http://www.gnu.org/software/gdb/documentation/>.
For help, type "help".
Type "apropos word" to search for commands related to "word"...
Reading symbols from xb_pmoled...done.
```

Now using for example `telnet` in another console connect to `TCP-TAP` using
the default port `7654`

```bash
telnet localhost 7654
```

You now have two consoles to the same `GDB` session. Continue as bellow in
*either* and notice how `GDB` accepts commands from either, and replies to both:

```
(gdb) tb main
Temporary breakpoint 1 at 0x4017be: file /home/hugo/xb-pmoled/main.c, line 83.
```
```
(gdb) run
Starting program: /home/hugo/xb-pmoled/BUILD/xb_pmoled
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".

Temporary breakpoint 1, main (argc=1, argv=0x7fffffffda58)
    at /home/mambrus/hugo/xb-pmoled/main.c:83
83      {
```
```
(gdb) list
78          .manager = 1,
80      };
81
82      int main(int argc, char **argv)
83      {
84          int i, j, rc, new_argc = argc;
85          char **new_argv = argv;
86          FILE *out_progress = stdout;
87
(gdb)

```

**NOTE:** There's a lot of trickery and things going on under the hood.
I.e.  don't skip this step until you're familiar with how it works.
It's also good to fall-back here in case you need to debug the set-up.

## Hook-up KDbg

This is the easy part...

Assuming you're already familiar with KDbg, all you have to do is to
replace the `gdb` command just as you did in the console example above.

![KDbg Settings-Global options](KDbg_Settings-Global_options.png)

Regardless of it seems to work or not, connect with `telnet` as soon as
you (re-)started `KDbg` as you did above. You should see every step the
GUI invokes on the back-end.

Below is an example-session debugging deeply-embedded a `STM32` based
application using [openOCD](http://openocd.org/) as `gdbserver` over a
`jtag` HW-interface. The `GDB` console session is in the lower right corner.

![kdbg with tcp-tap](kdbg_with_tcp-tap.png)

X-debugging deeply embedded systems is where `TCP-TAP`/`KDgb` gives the most
value/benefit.

### Quirks

* The following is a common issue:

```
---Type <return> to continue, or q <return> to quit---
```

If you see this you need to let `GDB` know that you don't want it to break
output up into chunks for human read as `KDbg` would still be waiting for
text to interpret.

Set the following option in a `.gdbinit` of from the `TCP-TAP` console:

```
set pagination off
```

* If you can't connect to TCP-TAP, it's usually because TCP-TAP is already
  running or because it's expecting connection on another port

* _"Re-starting telnet-session every-time I start up a new KDbg session is
  just annoying."_ This will help:

```bash
for ((;1;)); do telnet localhost 7654; sleep 1; done
```

* Debugging several *different processes* using TCP-TAP simultaneously
 requires non-default settings which are passed using environment
 variables.

* Command fill-in, page-up/down doesn't work. GDB has detected it's
  `stdin` is not a terminal, i.e. it has switched of it's `readline`
  support. I.e. `GDB` interprets input line-by-line instead of per-key
  literally. This is partly due to that `telnet` is operating _"canonical"_
  (line-by-line).

* GDB settings influencing session work-flow:

| Setting               |
| --------              |
| pagination            |
| interactive-mode      |
| tty                   |
| editing               |
| history exp           |

These quirks and more the following script wrapper will help you with:
[script3-gdb](https://github.com/mambrus/script3-gdb)
