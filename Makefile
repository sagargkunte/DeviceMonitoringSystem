all:
	gcc -DMG_ARCH=2 main.c mongoose.c -lws2_32 -o device_api.exe

run:
	./device_api.exe
