#pragma once

#include <windows.h>

HPALETTE CreateRoutine  (HWND) ;
void     PaintRoutine   (HDC, int, int) ;
void     TimerRoutine   (HDC, HPALETTE) ;
void     DestroyRoutine (HWND, HPALETTE) ;

void UpdateAnimationPalette (HDC, HPALETTE, UINT, const PALETTEENTRY *) ;
