/*----------------------------------------------
   PALANIM.cpp -- Palette Animation Shell Program
                (c) Charles Petzold, 1998
  ----------------------------------------------*/

#include "PalAnim.h"

LRESULT CALLBACK WndProc (HWND, UINT, WPARAM, LPARAM) ;

extern TCHAR szAppName [] ;
extern TCHAR szTitle [] ;

int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE hPrevInstance,
                    PSTR szCmdLine, int iCmdShow)
{
     HWND     hwnd ;
     MSG      msg ;
     WNDCLASS wndclass ;

     wndclass.style         = CS_HREDRAW | CS_VREDRAW ;
     wndclass.lpfnWndProc   = WndProc ;
     wndclass.cbClsExtra    = 0 ;
     wndclass.cbWndExtra    = 0 ;
     wndclass.hInstance     = hInstance ;
     wndclass.hIcon         = LoadIcon (NULL, IDI_APPLICATION) ;
     wndclass.hCursor       = LoadCursor (NULL, IDC_ARROW) ;
     wndclass.hbrBackground = (HBRUSH) GetStockObject (WHITE_BRUSH) ;
     wndclass.lpszMenuName  = NULL ;
     wndclass.lpszClassName = szAppName ;
     
     if (!RegisterClass (&wndclass))
     {
          MessageBox (NULL, TEXT ("This program requires Windows NT!"),
                      szAppName, MB_ICONERROR) ;
          return 0 ;
     }
     
     hwnd = CreateWindow (szAppName, szTitle, 
                          WS_OVERLAPPEDWINDOW, 
                          CW_USEDEFAULT, CW_USEDEFAULT,
                          CW_USEDEFAULT, CW_USEDEFAULT,
                          NULL, NULL, hInstance, NULL) ;

     if (!hwnd)
          return 0 ;

     ShowWindow (hwnd, iCmdShow) ;
     UpdateWindow (hwnd) ;

     while (GetMessage (&msg, NULL, 0, 0))
     {
          TranslateMessage (&msg) ;
          DispatchMessage (&msg) ;
     }
     return msg.wParam ;
}

static BOOL UsesSystemPalette (HWND hwnd)
{
     HDC hdc ;
     int iPalSize ;

     hdc = GetDC (hwnd) ;
     iPalSize = GetDeviceCaps (hdc, SIZEPALETTE) ;
     ReleaseDC (hwnd, hdc) ;

     return iPalSize == 256 ;
}

void UpdateAnimationPalette (HDC hdc, HPALETTE hPalette, UINT cEntries,
                             const PALETTEENTRY * ppe)
{
     if (hdc)
          AnimatePalette (hPalette, 0, cEntries, ppe) ;
     else
          SetPaletteEntries (hPalette, 0, cEntries, ppe) ;
}

static void PaintFrame (HDC hdc, HPALETTE hPalette, int cxClient, int cyClient)
{
     SelectPalette (hdc, hPalette, FALSE) ;
     RealizePalette (hdc) ;
     PaintRoutine (hdc, cxClient, cyClient) ;
}

LRESULT CALLBACK WndProc (HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
     static HPALETTE hPalette ;
     static HBITMAP  hBuffer ;
     static BOOL     bSystemPalette ;
     static int      cxClient, cyClient ;
     HDC             hdc, hdcMem ;
     PAINTSTRUCT     ps ;

     switch (message)
     {
     case WM_CREATE:
          bSystemPalette = UsesSystemPalette (hwnd) ;
          hPalette = CreateRoutine (hwnd) ;
          return hPalette ? 0 : -1 ;
     
     case WM_DISPLAYCHANGE:
          bSystemPalette = UsesSystemPalette (hwnd) ;
          if (hBuffer)
          {
               DeleteObject (hBuffer) ;
               hBuffer = NULL ;
          }
          InvalidateRect (hwnd, NULL, TRUE) ;
          return 0 ;

     case WM_SIZE:
          if (hBuffer)
          {
               DeleteObject (hBuffer) ;
               hBuffer = NULL ;
          }
          cxClient = LOWORD (lParam) ;
          cyClient = HIWORD (lParam) ;
          return 0 ;

     case WM_PAINT:
          hdc = BeginPaint (hwnd, &ps) ;

          if (!bSystemPalette && cxClient > 0 && cyClient > 0)
          {
               if (!hBuffer)
                    hBuffer = CreateCompatibleBitmap (hdc, cxClient, cyClient) ;

               hdcMem = hBuffer ? CreateCompatibleDC (hdc) : NULL ;

               if (hdcMem)
               {
                    SelectObject (hdcMem, hBuffer) ;
                    PaintFrame (hdcMem, hPalette, cxClient, cyClient) ;
                    BitBlt (hdc, 0, 0, cxClient, cyClient, hdcMem, 0, 0, SRCCOPY) ;
                    DeleteDC (hdcMem) ;
               }
               else
                    PaintFrame (hdc, hPalette, cxClient, cyClient) ;
          }
          else
               PaintFrame (hdc, hPalette, cxClient, cyClient) ;

          EndPaint (hwnd, &ps) ;
          return 0 ;

     case WM_TIMER:
          if (!bSystemPalette)
          {
               // True-color pixels keep their old colors until repainted.
               TimerRoutine (NULL, hPalette) ;
               InvalidateRect (hwnd, NULL, FALSE) ;
               return 0 ;
          }

          hdc = GetDC (hwnd) ;

          SelectPalette (hdc, hPalette, FALSE) ;

          TimerRoutine (hdc, hPalette) ;

          ReleaseDC (hwnd, hdc) ;
          return 0 ;

     case WM_QUERYNEWPALETTE:
          if (!bSystemPalette || !hPalette)
               return FALSE ;

          hdc = GetDC (hwnd) ;
          SelectPalette (hdc, hPalette, FALSE) ;
          RealizePalette (hdc) ;
          InvalidateRect (hwnd, NULL, TRUE) ;

          ReleaseDC (hwnd, hdc) ;
          return TRUE ;

     case WM_PALETTECHANGED:
          if (!bSystemPalette || !hPalette || (HWND) wParam == hwnd)
               break ;

          hdc = GetDC (hwnd) ;
          SelectPalette (hdc, hPalette, FALSE) ;
          RealizePalette (hdc) ;
          UpdateColors (hdc) ;

          ReleaseDC (hwnd, hdc) ;
          break ;

     case WM_DESTROY:
          if (hBuffer)
               DeleteObject (hBuffer) ;

          DestroyRoutine (hwnd, hPalette) ;
          PostQuitMessage (0) ;
          return 0 ;
     }
     return DefWindowProc (hwnd, message, wParam, lParam) ;
}
