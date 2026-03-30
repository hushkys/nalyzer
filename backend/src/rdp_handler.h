#pragma once
#include <windows.h>
#include <objidl.h> // Required for IStream in Gdiplus
#include <gdiplus.h>
#include <vector>

class RDPHandler {
public:
    static bool init();
    static std::vector<unsigned char> captureScreenSync();
    static void cleanup();

private:
    static int GetEncoderClsid(const WCHAR* format, CLSID* pClsid);
    static ULONG_PTR gdiplusToken;
};
