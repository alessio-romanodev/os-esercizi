all: start client server

start: start.c
	gcc -o start start.c

client: client.c header_msg.h
	gcc -o client client.c

server: server.c monitorpc.c header_monitor.h header_msg.h
	gcc -o server server.c monitorpc.c

clean:
	rm -f start client server