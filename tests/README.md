# Tests
Copy src/main.cpp to tests/game_copy.cpp with `int main(int,char**)` renamed to `int game_main()`,
then build test.cpp on Linux with -Isrc, SDL3 and -fsanitize=address,undefined.
(direct.h needs a one-line stub: #define _chdir chdir)
