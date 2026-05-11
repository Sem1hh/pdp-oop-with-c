hepsi: derle calistir

derle:
	gcc -I ./include/ -o ./lib/BuzDeviGezegen.o -c ./src/BuzDeviGezegen.c
	gcc -I ./include/ -o ./lib/CuceGezegen.o -c ./src/CuceGezegen.c
	gcc -I ./include/ -o ./lib/DosyaOkuma.o -c ./src/DosyaOkuma.c
	gcc -I ./include/ -o ./lib/GazDeviGezegen.o -c ./src/GazDeviGezegen.c
	gcc -I ./include/ -o ./lib/Gezegen.o -c ./src/Gezegen.c
	gcc -I ./include/ -o ./lib/GezegenList.o -c ./src/GezegenList.c
	gcc -I ./include/ -o ./lib/KayacGezegen.o -c ./src/KayacGezegen.c
	gcc -I ./include/ -o ./lib/Kisi.o -c ./src/Kisi.c
	gcc -I ./include/ -o ./lib/KisiList.o -c ./src/KisiList.c
	gcc -I ./include/ -o ./lib/Simulasyon.o -c ./src/Simulasyon.c
	gcc -I ./include/ -o ./lib/UzayAraci.o -c ./src/UzayAraci.c
	gcc -I ./include/ -o ./lib/UzayAraciList.o -c ./src/UzayAraciList.c
	gcc -I ./include/ -o ./lib/Zaman.o -c ./src/Zaman.c
	gcc -I ./include/ -o ./lib/main.o -c ./src/main.c

	
	gcc -I ./include/ -o ./bin/odev ./lib/BuzDeviGezegen.o ./lib/CuceGezegen.o ./lib/DosyaOkuma.o ./lib/GazDeviGezegen.o ./lib/Gezegen.o ./lib/GezegenList.o ./lib/KayacGezegen.o ./lib/Kisi.o ./lib/KisiList.o ./lib/Simulasyon.o ./lib/UzayAraci.o ./lib/UzayAraciList.o ./lib/Zaman.o ./lib/main.o
	
calistir:
	./bin/odev