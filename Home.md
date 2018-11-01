# TCP-TAP

![](logo.png)

# Introduction

tcp_tap is a small program originally intended to extend gdb front-ends that
lack a console (like for example kdbg). It can however be used for any
program which uses stdio to communicate (including interactive console
programs which communicate with the shell). tcp_tap sits in-between the
io-stream and listens at a port.

When someone connects to that port, a "tap" will be created for that client.
Everything sent in-between the original program and it's original client
will be replicated back and forth to the new client as well.

# Pages

* [Home](Home)
* [Use TCP-TAP with kdbg](Use_TCP-TAP_with_kdbg) - a use-case by example
* [How it works](How_it_works)
* [The old README](README) - In need of re-work
