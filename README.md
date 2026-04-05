# Temperature Sensor Device Simulator

## Overview

A simple C++ project that simulates an embedded device sending temperature data to a server over TCP.

---

## Features

* TCP socket communication
* Periodic data sending (client)
* Message parsing (server)

---

## Build

```bash
make
```

---

## Run

Terminal 1:

```bash
./server
```

Terminal 2:

```bash
./client
```

---

## Example

Server output:

```
Device: device01 | Temp: 35 | Uptime: 0s
```

---

## Tech

* C++
* Linux
* TCP/IP sockets
