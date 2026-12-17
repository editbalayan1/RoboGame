FLAGS = -std=c++17 -Wall -Wextra

game: *.cpp *.h
	g++ $(FLAGS) *.cpp -o game

run: game
	./game

clean:
	rm -f game
