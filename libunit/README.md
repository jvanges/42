*This project has been created as part of the 42 curriculum by jvan-ges.*

# Libunit (rush)

## Description

A micro unit-testing framework in C, written during a 42 rush: tests are
registered in lists ("launchers"), each one runs in a forked child process
and the framework reports `OK` / `KO` / `SEGV` / `BUSE` per test, with a
summary. The source lives in `rushes_libunit/` (`framework/` for the library
itself, `tests/` for the framework's own test suite and `real-tests/` for a
demo on real functions).

## AI usage

AI was used to help write this README and to reformat my functions so they
comply with the 42 Norm. The implementation of the functions themselves was
written by me.
