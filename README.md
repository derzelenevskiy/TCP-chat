# TCP-chat

Simple cross-process interaction demonstrator. Consists of server, client, connection protocol built from scratch with C++

## Features

- Client and server sessions built as state machines which ensures thread safety and error handling

<img src="states.jpg" alt="STATES">

- Chat history saved in ```chat-history.txt``` by server process


- Server commands (```/ping```, ```/history```, ```/clear```)


- Supports multiple client connections