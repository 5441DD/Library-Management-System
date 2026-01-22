all: proje

proje:
	gcc main.c Proje1.c -o proje

clean:
	del proje.exe