#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <fcntl.h>   // <-- necessário para _O_U16TEXT
#include <io.h>      // <-- necessário para _setmode
#include <wchar.h>   // <-- necessário para fgetws()

void PressUnicodeChar(wchar_t c) {
    INPUT input[2];

    // Pressionar tecla
    input[0].type = INPUT_KEYBOARD;
    input[0].ki.wVk = 0;
    input[0].ki.wScan = c;
    input[0].ki.dwFlags = KEYEVENTF_UNICODE;
    input[0].ki.time = 0;
    input[0].ki.dwExtraInfo = 0;

    // Soltar tecla
    input[1].type = INPUT_KEYBOARD;
    input[1].ki.wVk = 0;
    input[1].ki.wScan = c;
    input[1].ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
    input[1].ki.time = 0;
    input[1].ki.dwExtraInfo = 0;

    SendInput(2, input, sizeof(INPUT));
}

int main() {
    wchar_t texto[9999];

    // Permite entrada/saída em UTF-16 no terminal
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);

    wprintf(L"Digite o texto a ser digitado automaticamente:\n");
    fgetws(texto, sizeof(texto) / sizeof(wchar_t), stdin);

    wprintf(L"\nPressione qualquer tecla para iniciar...");
    _getch();

    wprintf(L"\nIniciando em 5 segundos, clique no campo de texto que deseja escrever...\n");
    Sleep(5000);

    wprintf(L"\nDigitando...\n");

    for (int i = 0; texto[i] != L'\0'; i++) {
        if (texto[i] == L'\n') continue;
        PressUnicodeChar(texto[i]);
        Sleep(10 + rand() % 20);
    }

    wprintf(L"\n\nConcluido!\n");
    return 0;
}
