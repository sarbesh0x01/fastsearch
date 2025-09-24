#include "app.hpp"

Application::Application() {}

void Application::WindowInitialize() {
    InitWindow(WindowWidth, WindowHeight, "Fast Search");
}

void Application::loadenv() {
    std::ifstream file("../.env");
    if (!file.is_open()) {
        std::cout << "Env file not opened" << std::endl;
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.find("api=") == 0) {
            apiKey = line.substr(4);
        }
        if (line.find("cx=") == 0) {
            cxKey = line.substr(3);
        }
    }
    
    std::cout << "Environment file loaded successfully" << std::endl;
}

void Application::SearchBox() {}

void Application::InitSystem() {
    searchbox = {WindowWidth / 30.0f, 0, 1000, 50};
    contentbox = {WindowWidth / 30.0f, 70, 1000, 890};
    historybox = {WindowWidth - 300.0f, 0, 250, 50};
    
    WindowInitialize();
    SetTargetFPS(60);
}

void Application::DrawTextOnScreen() {
    BeginDrawing();
    
    if (mouseOnText) {
        if (letterCount < MAX_INPUT_CHARS) {
            DrawText("_", 
                    (int)searchbox.x + 8 + MeasureText(query, 40), 
                    (int)searchbox.y + 12, 
                    40, 
                    MAROON);
        }
    }
    
    EndDrawing();
}

void Application::DrawApplication() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    
    // Draw the main UI boxes
    DrawRectangleRec(searchbox, LIGHTGRAY);
    DrawRectangleRec(historybox, PINK);
    DrawRectangleRec(contentbox, BLUE);
    
    // Highlight to indicate mouse is on the query box
    if (mouseOnText) {
        DrawRectangleLines((int)searchbox.x, 
                          (int)searchbox.y, 
                          (int)searchbox.width, 
                          (int)searchbox.height, 
                          BLUE);
    }
    
    // Draw query text
    DrawText(query, 
            (int)searchbox.x + 5, 
            (int)searchbox.y + 8, 
            40, 
            MAROON);
    
    // Draw search results
    if (!searchResults.empty()) {
        int yPos = (int)contentbox.y + 20; // Top padding
        
        for (size_t i = 0; i < searchResults.size() && i < 3; i++) {
            DrawWrappedText(searchResults[i], 
                           (int)contentbox.x + 20, 
                           yPos, 
                           18, 
                           WHITE, 
                           (int)contentbox.width - 40);
            yPos += 160; // Space between results
            
            // Draw separator line between results
            if (i < searchResults.size() - 1 && i < 2) {
                DrawLine((int)contentbox.x + 20, 
                        yPos - 20, 
                        (int)contentbox.x + (int)contentbox.width - 20, 
                        yPos - 20, 
                        GRAY);
            }
        }
    }
    
    // Draw status with better positioning
    DrawText(searchStatus.c_str(), 
            (int)contentbox.x + 20, 
            (int)contentbox.y + (int)contentbox.height - 40, 
            16, 
            LIGHTGRAY);
    
    EndDrawing();
}

void Application::PerformSearch() {
    if (letterCount <= 5) {
        return;
    }
    
    searchResults.clear();
    searchStatus = "Searching...";
    
    // Make safe query
    std::string safeQuery = query;
    for (char& c : safeQuery) {
        if (c == ' ') {
            c = '+';
        }
    }
    
    loadenv();
    
std::string command = "curl -s \"https://www.googleapis.com/customsearch/v1?key=" + 
                     apiKey + "&cx=" + cxKey + "&q=" + safeQuery + "\" > search.json";
    
    system(command.c_str());
    
    // Read and parse results
    std::ifstream file("search.json");
    std::string content((std::istreambuf_iterator<char>(file)), 
                       std::istreambuf_iterator<char>());
    file.close();
    
    // Parse JSON response for search results
    size_t itemsStart = content.find("\"items\"");
    if (itemsStart != std::string::npos) {
        size_t pos = itemsStart;
        int resultCount = 0;
        
        // Find up to 7 results
        while (resultCount < 7 && 
               (pos = content.find("\"title\": \"", pos)) != std::string::npos) {
            
            // Extract title
            pos += 10; // Skip "title": "
            size_t titleEnd = content.find("\"", pos);
            if (titleEnd == std::string::npos) {
                break;
            }
            std::string title = content.substr(pos, titleEnd - pos);
            
            // Find corresponding snippet
            size_t snippetPos = content.find("\"snippet\": \"", titleEnd);
            if (snippetPos != std::string::npos) {
                snippetPos += 12; // Skip "snippet": "
                size_t snippetEnd = content.find("\"", snippetPos);
                if (snippetEnd != std::string::npos) {
                    std::string snippet = content.substr(snippetPos, snippetEnd - snippetPos);
                    
                    // Combine title and snippet
                    std::string result = title + "\n\n" + snippet;
                    searchResults.push_back(result);
                    resultCount++;
                    pos = snippetEnd;
                } else {
                    break;
                }
            } else {
                break;
            }
        }
        
        if (searchResults.empty()) {
            searchResults.push_back("No detailed results found");
            searchStatus = "No results";
        } else {
            searchStatus = "Found " + std::to_string(searchResults.size()) + " results";
        }
    } else {
        searchResults.push_back("No search results available");
        searchStatus = "No results";
    }
}

void Application::DrawWrappedText(const std::string& text, 
                                 int x, 
                                 int y, 
                                 int fontSize, 
                                 Color color, 
                                 int maxWidth) {
    int currentX = x;
    int currentY = y;
    int spaceWidth = MeasureText(" ", fontSize);
    int lineHeight = fontSize + 12; // More spacing between lines
    
    // Handle newlines first
    std::istringstream lines(text);
    std::string line;
    bool isFirstLine = true;
    
    while (std::getline(lines, line)) {
        currentX = x;
        
        // If this is title (first line), make it bigger and bold-looking
        int currentFontSize = fontSize;
        Color currentColor = color;
        
        if (isFirstLine && !line.empty()) {
            currentFontSize = fontSize + 6; // Bigger title
            currentColor = YELLOW; // Bright color for title
            lineHeight = currentFontSize + 8;
            isFirstLine = false;
        } else {
            lineHeight = fontSize + 8;
        }
        
        // Process each line word by word
        std::istringstream words(line);
        std::string word;
        
        while (words >> word) {
            int wordWidth = MeasureText(word.c_str(), currentFontSize);
            
            // Check if word fits on current line
            if (currentX + wordWidth > x + maxWidth && currentX > x) {
                currentX = x; // Start new line
                currentY += lineHeight;
            }
            
            DrawText(word.c_str(), currentX, currentY, currentFontSize, currentColor);
            currentX += wordWidth + MeasureText(" ", currentFontSize);
        }
        
        // Move to next line after processing all words in current line
        currentY += lineHeight + 8; // Extra space between title and content
    }
}
