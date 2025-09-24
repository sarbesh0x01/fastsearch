#include "app.hpp"

int main() {
  Application myapp;
  myapp.InitSystem();
  while (!WindowShouldClose()) {
    if (CheckCollisionPointRec(GetMousePosition(), myapp.searchbox))
      myapp.mouseOnText = true;
    else
      myapp.mouseOnText = false;
    int key = GetCharPressed();
    while (key > 0) {

      if ((key >= 32) && (key <= 125)) {

        myapp.query[myapp.letterCount] = (char)key;
        myapp.query[myapp.letterCount + 1] = '\0'; // Add null
        myapp.letterCount++;
      }
      key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE)) {
      if (myapp.letterCount > 0) {
        myapp.letterCount--;
        myapp.query[myapp.letterCount] = '\0';
      }
    }
    if (IsKeyPressed(KEY_ENTER)) {
	myapp.PerformSearch();
      // call a function to do search
   }
    myapp.DrawApplication();
  }
  return 0;
}
