cmake_minimum_required(VERSION 3.23)
project(1_bang__1_kill_ C)

set(CMAKE_C_STANDARD 99)

add_executable(1_bang__1_kill_ main.c Carte.c Carte.h Giocatore.c Giocatore.h Mazzo.c Mazzo.h EffectCarte.c EffectCarte.h)
