#include <windows.h>
#include <stdio.h>

#define ID_EDIT1    1
#define ID_EDIT2    2
#define ID_BTN_ADD  3
#define ID_BTN_SUB  4
#define ID_BTN_MUL  5
#define ID_BTN_DIV  6

HWND hEdit1, hEdit2;
HBRUSH hBgBrush;

LRESULT CALLBACK WndProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam) {
	switch(Message) {

		case WM_CREATE: {
			hBgBrush = CreateSolidBrush(RGB(220, 0, 100));

			CreateWindowEx(0, "STATIC", "Please input two numbers",
				WS_VISIBLE | WS_CHILD | SS_CENTER,
				10, 10, 220, 20,
				hwnd, NULL, GetModuleHandle(NULL), NULL);

			hEdit1 = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "",
				WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL,
				40, 35, 160, 25,
				hwnd, (HMENU)ID_EDIT1, GetModuleHandle(NULL), NULL);

			hEdit2 = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "",
				WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL,
				40, 70, 160, 25,
				hwnd, (HMENU)ID_EDIT2, GetModuleHandle(NULL), NULL);

			CreateWindowEx(0, "BUTTON", "+",
				WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
				15, 110, 45, 30,
				hwnd, (HMENU)ID_BTN_ADD, GetModuleHandle(NULL), NULL);

			CreateWindowEx(0, "BUTTON", "-",
				WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
				65, 110, 45, 30,
				hwnd, (HMENU)ID_BTN_SUB, GetModuleHandle(NULL), NULL);

			CreateWindowEx(0, "BUTTON", "*",
				WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
				115, 110, 45, 30,
				hwnd, (HMENU)ID_BTN_MUL, GetModuleHandle(NULL), NULL);

			CreateWindowEx(0, "BUTTON", "/",
				WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
				165, 110, 45, 30,
				hwnd, (HMENU)ID_BTN_DIV, GetModuleHandle(NULL), NULL);

			break;
		}

		case WM_ERASEBKGND: {
			HDC hdc = (HDC)wParam;
			RECT rect;
			GetClientRect(hwnd, &rect);
			FillRect(hdc, &rect, hBgBrush);
			return 1;
		}

		case WM_CTLCOLORSTATIC: {
			HDC hdc = (HDC)wParam;
			SetBkColor(hdc, RGB(220, 0, 100));
			SetTextColor(hdc, RGB(255, 255, 255));
			return (LRESULT)hBgBrush;
		}

		case WM_COMMAND: {
			char buf1[100], buf2[100], result[100];
			double num1, num2, ans;

			GetWindowText(hEdit1, buf1, 100);
			GetWindowText(hEdit2, buf2, 100);
			num1 = atof(buf1);
			num2 = atof(buf2);

			switch (LOWORD(wParam)) {
				case ID_BTN_ADD:
					ans = num1 + num2;
					sprintf(result, "%f", ans);
					MessageBox(hwnd, result, "Result", MB_OK);
					break;
				case ID_BTN_SUB:
					ans = num1 - num2;
					sprintf(result, "%f", ans);
					MessageBox(hwnd, result, "Result", MB_OK);
					break;
				case ID_BTN_MUL:
					ans = num1 * num2;
					sprintf(result, "%f", ans);
					MessageBox(hwnd, result, "Result", MB_OK);
					break;
				case ID_BTN_DIV:
					if (num2 == 0) {
						MessageBox(hwnd, "Cannot divide by zero!", "Error", MB_OK);
					} else {
						ans = num1 / num2;
						sprintf(result, "%f", ans);
						MessageBox(hwnd, result, "Result", MB_OK);
					}
					break;
			}
			break;
		}

		case WM_DESTROY: {
			DeleteObject(hBgBrush);
			PostQuitMessage(0);
			break;
		}

		default:
			return DefWindowProc(hwnd, Message, wParam, lParam);
	}
	return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	WNDCLASSEX wc;
	HWND hwnd;
	MSG msg;

	memset(&wc, 0, sizeof(wc));
	wc.cbSize        = sizeof(WNDCLASSEX);
	wc.lpfnWndProc   = WndProc;
	wc.hInstance     = hInstance;
	wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = CreateSolidBrush(RGB(220, 0, 100));
	wc.lpszClassName = "WindowClass";
	wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
	wc.hIconSm       = LoadIcon(NULL, IDI_APPLICATION);

	if(!RegisterClassEx(&wc)) {
		MessageBox(NULL, "Window Registration Failed!", "Error!", MB_ICONEXCLAMATION|MB_OK);
		return 0;
	}

	hwnd = CreateWindowEx(0, "WindowClass", "My Calculator",
		WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
		CW_USEDEFAULT, CW_USEDEFAULT,
		250, 200,
		NULL, NULL, hInstance, NULL);

	if(hwnd == NULL) {
		MessageBox(NULL, "Window Creation Failed!", "Error!", MB_ICONEXCLAMATION|MB_OK);
		return 0;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	while(GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return msg.wParam;
}