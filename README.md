# bpm_calculator
Simple app that requires a .mp3 file as input and print the calculated bpm of the music<br>
This is intended to be a challenge, using no library or external<br>
Im creating this as a mean to learn to manipulate mp3 files<br>

# Usage
Start by building the project, and simply use it
```
cmake build
cd build
make
./bpm_calculator path/to/file.mp4
```

# TODO stuff
- Im not parsing the ID3v2 flags, if the file has an extended headers i won't parse the file correctly
