#pragma once

#include <format>
#include <iostream>
#include <raylib.h>
#include <vector>
#include <sstream>
#include <cstdlib>

#include <fstream>

#define MAX_INPUT_CHARS 41

class Application {
public:
  Application();
  void WindowInitialize();
  void InitSystem();
  void SearchBox();
  void ResultBox();
  void DrawApplication();
  void DrawTextOnScreen();
  void PerformSearch();
    void loadenv();
void DrawWrappedText(const std::string& text, int x, int y, int fontSize, Color color, int maxWidth);

    // Is mouse on screenbox
std::string apiKey;
    std::string cxKey;
std::vector<std::string> searchResults;
std::string searchStatus;
  bool mouseOnText;
  char query[MAX_INPUT_CHARS + 1] =
      "\0"; // NOTE: One extra space required for null terminator char '\0'
  int letterCount = 0;

    // Just Places Where Things Will be Drawn  
  Rectangle searchbox;
  Rectangle historybox;
  Rectangle contentbox;

private:
  const int WindowHeight{1000};
  const int WindowWidth{1400};
};
