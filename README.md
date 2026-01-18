# Authoritative Multiplayer Game Server Prototype

## Overview
A concurrent, authoritative game server built from the ground up to explore low-level systems programming, C socket API, Java game design, and cross-language synchronization.

## Tech
* **Server:** C (POSIX Threads, C Socket API)
* **Client:** Java (Multithreaded, Maven for dependency management)


## Build and Conception
### 1. Server
* Designed a handshake to coordinate server's clients (ACK of both TCP and UDP packets sent), and multiple lobbies to handle more events.
* Implemented mutex locks for shared objects, and POSIX threads for multiple client's handling
* Planned to make the server authoritative to prevent easy network cheating by sending prepared packets

### 2. Client
* Used **Swing** for UI, user inputs, and ease of panel handling.
* Integrated **Maven** for package management and structured builds.
* Implemented the JPanel handling for different states, as game, and lobby wait

---

## Limitations and continuance
This project reached a stall after 60+ hours of development. The experience provided deep insights into the limitations of C for higher level design:

* **Architectural Scaling:** As the authoritative logic grew, the lack of high-level abstractions (like RAII or polymorphism) significantly increased boilerplate and memory management overhead.
* **Data Serialization:** Manual byte-packing for cross-language communication proved error-prone across different architectures.

### Planned improvements
* Redesign Server side in C++
* Use Protocol Buffers for message handling
