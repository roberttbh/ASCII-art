all: 
	gcc ./main.c ./stb_image.h -lm -o ascii
	./ascii
	rm ./ascii