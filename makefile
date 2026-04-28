motion_detection:
	g++ -o motion_detection motion_detection.cpp `pkg-config --cflags --libs opencv4`

clean:
	rm -f motion_detection
