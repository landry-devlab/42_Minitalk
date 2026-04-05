*This project has been created as part of the 42 curriculum by llarrive.*

## Project name : 
Minitalk

## Description :
The objective of the Minitalk project is to write two programs that communicate with each other.
The aim is to improve the student’s C programming skills and to provide a first introduction to Unix signal-based communication.

The first program, named "server", must display its PID (Process Identification Number) on the standard output.
The second program, named "client", sends a string message to the server. The server must print this message to the standard output once the entire message has been received.

To communicate, only the signals SIGUSR1 and SIGUSR2 may be used. Communication must be fast (at least 100 characters per second), and the server must be able to receive messages from multiple clients in succession without needing to be restarted.

The bonus version requires the server to send an acknowledgment signal to the client, which will then display a confirmation message. The bonus should also support all Unicode characters (such as emojis, for example).

The subject of the exercise is under *Version 5.0*.

## My approach

For this project, my initial approach was to understand how signals work by writing simple programs capable of sending and receiving signals. Then, I designed the overall structure of the project using the following pseudocode before implementing the full program.

An interesting point was realizing that some operations were faster than others, which caused signal handling to fail. Using the usleep() and good timing calculation function right after sending a signal helped to properly sequence each step.

A key design decision was to send first the string length to the server, allowing him to allocate the appropriate buffer size to store the incomming signals, and then print the string message once the final char ('\0') received.

Testing the project with Valgrind significantly slows down the signal processing, which can lead to lost signals and cause the program to fail.


## Instruction :
To run the project, follow these steps:

1 - Compile the program: 

*Command:* 
```bash
make
```
for bonus run "make bonus"

2 - Run first the server program:
```bash
./server
```
or "server_bonus"

Server will print its PID number and will wait for signal.

3 - Open a new terminal and run the client program with the PID number as second argument, and the sentence to send as third argument.

```bash
./client <PID> <sting to send>
```
or "./server_bonus <PID> <string>"

## verification

### mandatory part: 

The string provided as input should be printed on the server terminal. The server must be able to receive multiple messages in succession and print them without needing to be restarted.

### bonus part: 
The server must acknowledge receipt of the message to the client.

Unicode characters must be supported. Exemple : 
Hello 🌍 — Programming in C is fun 💻✨, even with signals like SIGUSR1 & SIGUSR2 🚀!


## Ressources :

### General ressources for minitalk
- Book : 

Programmation système en C sous Linux : Signaux, processus, threads, IPC et sockets - Christophe Blaess.

- General explanations about signals:

[Envoyer et intercepter un signal en C - Mia Combeau](https://www.codequoi.com/envoyer-et-intercepter-un-signal-en-c/)

- Minitalk/Signal youtube playlist:

[Minitalk - Damilare Oduwole](https://www.youtube.com/playlist?list=PL9LZM-hWdUvsqXxqghK5H1fF07nCV9MyF)

- Signal function manuals:

[Debian - signal - Panorama des signaux](https://manpages.debian.org/jessie/manpages-fr/signal.7.fr.html)



### Use of AI
For this project, AI was mainly used as a guide for problem-solving, in a peer-student–like configuration.