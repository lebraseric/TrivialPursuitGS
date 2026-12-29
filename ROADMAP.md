# Roadmap

Ideas for the next release, probably 2.0. This is an open list: nothing here is scheduled, and new ideas can be added at any time.

## Questions

- [ ] Fetch trivia questions from a remote server, through the FujiNet network device. The `fujinet` branch holds a 2023 prototype (`src/sp.c`, `src/trivapi.c`), based on a version of the game older than 1.02.

## Sound

- [ ] Improve the sounds, starting with a more realistic die roll. The new sounds will be a signature of this release.

## Graphics

- [ ] Improve the graphics, with antialiasing.

## Texts

- [ ] Update the general information. The French texts still send players to the Minitel server (3614 RTEL1 / RTEL2), while the English ones give the GitHub address. See the French table in `src/textes.c`.
