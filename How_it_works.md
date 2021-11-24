
How `TCP-TAP` works explained with the KGdb-GDB front-end/back-end use-case.

Many other scenarios are possible, but here is where `TCP-TAP` shines and what
it was made for.  

## Front-end / back-end normal operation

![](KDbg_GDB_nornal.gif)

## Principle of `TCP-TAP` operation and internals overview

![](KDbg_GDB_TCP-TAP_principle_simplified.gif)

## Full overview of what front-end sees

From front-ends perspective it still sees and interact with only
one process using the same protocol (i.e. any as data/interfaces
are unmodified) that it was designed for. The whole cluster of
additional features and processes are invisible to it.

![](KDbg_GDB_What_FE_sees.gif)
