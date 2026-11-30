#include <LITW/widgets/text/LargeTextInput.hpp>
#include <sstream>

namespace litw {

    LargeTextInput::LargeTextInput(int x, int y, int h, int w, std::vector<std::string>* target, bool hi)
        : lines(target), height(h), width(w), highligh(hi) {
        this->x = x;
        this->y = y;
        this->focusable = true;
        if (lines && lines->empty()) {
            lines->push_back("");
        }
    }

    LargeTextInput::LargeTextInput(int h, int w, std::vector<std::string>* target, bool hi)
        : lines(target), height(h), width(w), highligh(hi) {
        this->x = 0;
        this->y = 0;
        this->focusable = true;
        if (lines && lines->empty()) {
            lines->push_back("");
        }
    }

    int LargeTextInput::GetWidth() const { return width; }
    int LargeTextInput::GetHeight() const { return height; }

    bool LargeTextInput::IsInMultiLineComment(int targetLine) {
        if (!lines) return false;
        bool inComment = false;
        for (int i = 0; i <= targetLine && i < (int)lines->size(); ++i) {
            const std::string& line = (*lines)[i];
            for (size_t col = 0; col < line.size(); ++col) {
                if (!inComment && col + 1 < line.size() && line[col] == '/' && line[col + 1] == '*') {
                    inComment = true;
                    col++;
                }
                else if (inComment && col + 1 < line.size() && line[col] == '*' && line[col + 1] == '/') {
                    inComment = false;
                    col++;
                }
                else if (!inComment && col + 1 < line.size() && line[col] == '/' && line[col + 1] == '/') {
                    break;
                }
            }
        }
        return inComment;
    }

    void LargeTextInput::HighlightLine(std::ostream& buffer, const std::string& line, int width, const std::string& bg, bool& inMultiLineComment) {
        std::string kwColor = "\033[38;2;128;220;250m";
        std::string typeColor = "\033[38;2;53;132;215m";
        std::string customType = "\033[38;2;40;180;180m";
        std::string funcColor = "\033[38;2;220;220;130m";
        std::string strColor = "\033[38;2;206;145;120m";
        std::string numColor = "\033[38;2;181;206;168m";
        std::string preColor = "\033[38;2;197;134;192m";
        std::string opColor = "\033[38;2;212;212;212m";
        std::string varColor = "\033[38;2;156;220;254m";
        std::string commentColor = "\033[38;2;106;153;85m";
        std::string lastToken = "";
        bool expectingTypeName = false;

        for (int col = 0; col < width; ++col) {
            if (col >= static_cast<int>(line.size())) {
                buffer << " ";
                continue;
            }
            bool highlighted = false;

            if (inMultiLineComment) {
                int end = col;
                while (end < static_cast<int>(line.size())) {
                    if (end + 1 < static_cast<int>(line.size()) && line[end] == '*' && line[end + 1] == '/') {
                        end += 2;
                        inMultiLineComment = false;
                        break;
                    }
                    end++;
                }
                buffer << commentColor << line.substr(col, end - col) << bg;
                col = end - 1;
                highlighted = true;
                lastToken = "";
                expectingTypeName = false;
            }
            else if (col + 1 < static_cast<int>(line.size()) && line[col] == '/' && line[col + 1] == '/') {
                buffer << commentColor << line.substr(col) << bg;
                col = width - 1;
                highlighted = true;
                lastToken = "";
                expectingTypeName = false;
            }
            else if (col + 1 < static_cast<int>(line.size()) && line[col] == '/' && line[col + 1] == '*') {
                inMultiLineComment = true;
                int end = col + 2;
                while (end < static_cast<int>(line.size())) {
                    if (end + 1 < static_cast<int>(line.size()) && line[end] == '*' && line[end + 1] == '/') {
                        end += 2;
                        inMultiLineComment = false;
                        break;
                    }
                    end++;
                }
                buffer << commentColor << line.substr(col, end - col) << bg;
                col = end - 1;
                highlighted = true;
                lastToken = "";
                expectingTypeName = false;
            }
            else if (line[col] == '"' || line[col] == '\'') {
                char quote = line[col];
                int end = col + 1;
                while (end < static_cast<int>(line.size()) && line[end] != quote) {
                    if (line[end] == '\\' && end + 1 < static_cast<int>(line.size())) end++;
                    end++;
                }
                if (end < static_cast<int>(line.size())) end++;
                buffer << strColor << line.substr(col, end - col) << bg;
                col = end - 1;
                highlighted = true;
                lastToken = "";
                expectingTypeName = false;
            }
            else if (line[col] == '#') {
                int end = col + 1;
                while (end < static_cast<int>(line.size()) && (isalnum((unsigned char)line[end]) || line[end] == '_')) end++;
                buffer << preColor << line.substr(col, end - col) << bg;
                col = end - 1;
                highlighted = true;
                lastToken = "";
                expectingTypeName = false;
            }
            else if (col + 1 < static_cast<int>(line.size())) {
                std::string duo = line.substr(col, 2);
                if (duo == "<<" || duo == ">>" || duo == "::" || duo == "->" || duo == "==" || duo == "!=" || duo == "<=" || duo == ">=") {
                    buffer << opColor << duo << bg;
                    col += 1;
                    highlighted = true;
                    lastToken = "";
                    expectingTypeName = false;
                }
            }

            if (!highlighted && std::string("+-*/%=!<>|&;{},().[]").find(line[col]) != std::string::npos) {
                buffer << opColor << line[col] << bg;
                highlighted = true;
                if (line[col] == ';' || line[col] == '{' || line[col] == '}') {
                    lastToken = "";
                    expectingTypeName = false;
                }
            }

            if (!highlighted && isdigit((unsigned char)line[col]) && (col == 0 || !isalnum((unsigned char)line[col - 1]))) {
                int end = col;
                if (line[col] == '0' && col + 1 < static_cast<int>(line.size()) && (line[col + 1] == 'x' || line[col + 1] == 'X')) {
                    end += 2;
                    while (end < static_cast<int>(line.size()) && isxdigit((unsigned char)line[end])) end++;
                }
                else {
                    while (end < static_cast<int>(line.size()) && (isdigit((unsigned char)line[end]) || line[end] == '.' || line[end] == 'f' || line[end] == 'U' || line[end] == 'L')) end++;
                }
                buffer << numColor << line.substr(col, end - col) << bg;
                col = end - 1;
                highlighted = true;
                lastToken = "";
                expectingTypeName = false;
            }

            if (!highlighted && (isalpha((unsigned char)line[col]) || line[col] == '_')) {
                int start = col;
                int end = col;
                while (end < static_cast<int>(line.size()) && (isalnum((unsigned char)line[end]) || line[end] == '_')) {
                    end++;
                }
                std::string identifier = line.substr(start, end - start);

                bool isKw = std::find(keywords.begin(), keywords.end(), identifier) != keywords.end();
                bool isTy = std::find(types.begin(), types.end(), identifier) != types.end();

                if (expectingTypeName) {
                    types.insert(identifier);
                    buffer << customType << identifier << bg;
                    lastToken = identifier;
                    expectingTypeName = false;
                }
                else if (identifier == "struct" || identifier == "class" || identifier == "enum" || identifier == "typename") {
                    buffer << kwColor << identifier << bg;
                    expectingTypeName = true;
                    lastToken = identifier;
                }
                else if (isKw) {
                    buffer << kwColor << identifier << bg;
                    lastToken = identifier;
                }
                else if (isTy) {
                    buffer << typeColor << identifier << bg;
                    lastToken = identifier;
                }
                else if (end < static_cast<int>(line.size()) && line[end] == '(') {
                    buffer << funcColor << identifier << bg;
                    lastToken = "";
                }
                else if (types.find(identifier) != types.end()) {
                    buffer << customType << identifier << bg;
                    lastToken = identifier;
                }
                else {
                    if (types.find(lastToken) != types.end() || std::find(types.begin(), types.end(), lastToken) != types.end()) {
                        knownVariables.insert(identifier);
                        lastToken = "";
                    }

                    if (knownVariables.find(identifier) != knownVariables.end()) {
                        buffer << varColor << identifier << bg;
                    }
                    else {
                        buffer << identifier;
                    }
                }

                col = end - 1;
                highlighted = true;
            }
            if (!highlighted) {
                buffer << line[col];
            }
        }
    }

    bool LargeTextInput::WantsRawInput() { return isWriting; }

    void LargeTextInput::UpdateSnippetPreview() {
        if (lines->empty() || cursorY >= lines->size()) {
            activeSnippetPreview = "";
            return;
        }

        const std::string& currentLine = (*lines)[cursorY];
        int startX = cursorX;
        while (startX > 0 && (std::isalnum(currentLine[startX - 1]) || currentLine[startX - 1] == '#')) {
            startX--;
        }

        if (startX == cursorX) {
            activeSnippetPreview = "";
            return;
        }

        std::string word = currentLine.substr(startX, cursorX - startX);
        auto it = snippets.find(word);
        if (it != snippets.end()) {
            std::string preview = it->second;
            size_t pos;
            while ((pos = preview.find("$1")) != std::string::npos) preview.erase(pos, 2);
            while ((pos = preview.find("$0")) != std::string::npos) preview.erase(pos, 2);
            if (preview.rfind(word, 0) == 0) {
                preview.erase(0, word.size());
            }

            activeSnippetPreview = preview;
            snippetPreviewLine = cursorY;
            snippetPreviewCol = cursorX;
        }
        else {
            activeSnippetPreview = "";
        }
    }

    void LargeTextInput::HandleRawInput() {
        if (!lines || lines->empty()) return;

        cursorY = std::max(0, std::min(cursorY, (int)lines->size() - 1));
        cursorX = std::max(0, std::min(cursorX, (int)(*lines)[cursorY].size()));

        int key = readKey();
        bool isUp = (key == 1072 || key == 1065);
        bool isDown = (key == 1080 || key == 1066);
        bool isRight = (key == 1077 || key == 1067);
        bool isLeft = (key == 1075 || key == 1068);
        if (key == mouse_exiter_raw_code) {
            isWriting = false;
            return;
        }
        if (isLeft) {
            if (cursorX > 0) {
                cursorX--;
            }
            else if (cursorY > 0) {
                cursorY--;
                cursorX = (*lines)[cursorY].size();
            }
            return;
        }
        if (isRight) {
            if (cursorX < (int)(*lines)[cursorY].size()) {
                cursorX++;
            }
            else if (cursorY < (int)lines->size() - 1) {
                cursorY++;
                cursorX = 0;
            }
            return;
        }
        if (isUp) {
            if (cursorY > 0) {
                cursorY--;
                cursorX = std::min(cursorX, (int)(*lines)[cursorY].size());
            }
            return;
        }
        if (isDown) {
            if (cursorY < (int)lines->size() - 1) {
                cursorY++;
                cursorX = std::min(cursorX, (int)(*lines)[cursorY].size());
            }
            return;
        }
        if (mode == COMMAND) {
            if (key == '\r' || key == '\n' || key == 13) {
                isWriting = false;
                return;
            }

            switch (key) {
            case 'v':
                mode = VISUAL;
                visualAnchorX = cursorX;
                visualAnchorY = cursorY;
                return;
            case 'i':
                mode = INSERT;
                return;
            case 'a':
                mode = INSERT;
                if (cursorX < (int)(*lines)[cursorY].size()) cursorX++;
                return;
            case 'A':
                mode = INSERT;
                cursorX = (int)(*lines)[cursorY].size();
                return;
            case 'h': if (cursorX > 0) cursorX--; return;
            case 'l': if (cursorX < (int)(*lines)[cursorY].size()) cursorX++; return;
            case 'k': if (cursorY > 0) cursorY--; return;
            case 'j': if (cursorY < (int)lines->size() - 1) cursorY++; return;
            case '0':
                cursorX = 0;
                return;
            case '^': {
                const std::string& line = (*lines)[cursorY];
                cursorX = 0;
                while (cursorX < static_cast<int>(line.size()) && (line[cursorX] == ' ' || line[cursorX] == '\t')) {
                    cursorX++;
                }
                return;
            }
            case '$':
                cursorX = std::max(0, (int)(*lines)[cursorY].size() - 1);
                return;
            case 'g':
                if (readKey() == 'g') {
                    cursorY = 0;
                    cursorX = 0;
                }
                return;
            case 'G':
                cursorY = (int)lines->size() - 1;
                cursorX = 0;
                return;
            case 'w': {
                const std::string& line = (*lines)[cursorY];
                while (cursorX < static_cast<int>(line.size()) && !isalnum(line[cursorX]) && line[cursorX] != '_') cursorX++;
                while (cursorX < static_cast<int>(line.size()) && (isalnum(line[cursorX]) || line[cursorX] == '_')) cursorX++;
                while (cursorX < static_cast<int>(line.size()) && line[cursorX] == ' ') cursorX++;
                if (cursorX >= static_cast<int>(line.size()) && cursorY < (int)lines->size() - 1) {
                    cursorY++;
                    cursorX = 0;
                }
                return;
            }
            case 'b': {
                if (cursorX == 0 && cursorY > 0) {
                    cursorY--;
                    cursorX = (*lines)[cursorY].size();
                }
                const std::string& line = (*lines)[cursorY];
                while (cursorX > 0 && line[cursorX - 1] == ' ') cursorX--;
                while (cursorX > 0 && (isalnum(line[cursorX - 1]) || line[cursorX - 1] == '_')) cursorX--;
                return;
            }
            case 'x':
                if (cursorX < (int)(*lines)[cursorY].size()) {
                    (*lines)[cursorY].erase(cursorX, 1);
                }
                return;
            case 'd':
                if (readKey() == 'd') {
                    copyToClipboard((*lines)[cursorY] + "\n");
                    lines->erase(lines->begin() + cursorY);
                    if (lines->empty()) lines->push_back("");
                    cursorY = std::max(0, std::min(cursorY, (int)lines->size() - 1));
                    cursorX = 0;
                }
                return;
            case 'y':
                if (readKey() == 'y') {
                    copyToClipboard((*lines)[cursorY] + "\n");
                }
                return;
            }
        }
        else if (mode == VISUAL) {
            if (key == 27) {
                mode = COMMAND;
                return;
            }
            switch (key) {
            case 'h': if (cursorX > 0) cursorX--; return;
            case 'l': if (cursorX < (int)(*lines)[cursorY].size()) cursorX++; return;
            case 'k': if (cursorY > 0) cursorY--; return;
            case 'j': if (cursorY < (int)lines->size() - 1) cursorY++; return;
            case '0': cursorX = 0; return;
            case '$': cursorX = std::max(0, (int)(*lines)[cursorY].size()); return;
            }
            int startY = std::min(visualAnchorY, cursorY);
            int endY = std::max(visualAnchorY, cursorY);
            int startX = (visualAnchorY < cursorY) ? visualAnchorX : (visualAnchorY > cursorY ? cursorX : std::min(visualAnchorX, cursorX));
            int endX = (visualAnchorY < cursorY) ? cursorX : (visualAnchorY > cursorY ? visualAnchorX : std::max(visualAnchorX, cursorX));
            if (key == 'y') {
                std::string selectedText = "";
                for (int y = startY; y <= endY; ++y) {
                    const std::string& line = (*lines)[y];
                    int selStart = (y == startY) ? startX : 0;
                    int selEnd = (y == endY) ? std::min(endX + 1, static_cast<int>(line.size())) : static_cast<int>(line.size());

                    if (selStart < static_cast<int>(line.size())) {
                        selectedText += line.substr(selStart, selEnd - selStart);
                    }
                    if (y < endY) selectedText += "\n";
                }
                copyToClipboard(selectedText);
                mode = COMMAND;
                return;
            }
            if (key == 'd' || key == 'x') {
                std::string selectedText = "";
                for (int y = startY; y <= endY; ++y) {
                    const std::string& line = (*lines)[y];
                    int selStart = (y == startY) ? startX : 0;
                    int selEnd = (y == endY) ? std::min(endX + 1, static_cast<int>(line.size())) : static_cast<int>(line.size());

                    if (selStart < static_cast<int>(line.size())) {
                        selectedText += line.substr(selStart, selEnd - selStart);
                    }
                    if (y < endY) selectedText += "\n";
                }
                copyToClipboard(selectedText);

                if (startY == endY) {
                    std::string& line = (*lines)[startY];
                    int deleteLen = std::min(endX + 1, static_cast<int>(line.size())) - startX;
                    if (startX < static_cast<int>(line.size()) && deleteLen > 0) {
                        line.erase(startX, deleteLen);
                    }
                }
                else {
                    std::string startPrefix = (*lines)[startY].substr(0, startX);
                    std::string endSuffix = (endX + 1 < (int)(*lines)[endY].size()) ? (*lines)[endY].substr(endX + 1) : "";

                    (*lines)[startY] = startPrefix + endSuffix;
                    lines->erase(lines->begin() + startY + 1, lines->begin() + endY + 1);
                }

                if (lines->empty()) lines->push_back("");

                cursorY = startY;
                cursorX = startX;
                mode = COMMAND;
                return;
            }
        }
        else if (mode == INSERT) {
            if (key == 27) {
                mode = COMMAND;
                return;
            }
            if (key == 8 || key == 127) {
                if (cursorX > 0) {
                    (*lines)[cursorY].erase(cursorX - 1, 1);
                    cursorX--;
                }
                else if (cursorY > 0) {
                    cursorX = (*lines)[cursorY - 1].size();
                    (*lines)[cursorY - 1] += (*lines)[cursorY];
                    lines->erase(lines->begin() + cursorY);
                    cursorY--;
                }
                return;
            }
            if (key == '\n' || key == '\r') {
                const std::string& currentLine = (*lines)[cursorY];
                size_t indentCount = 0;
                while (indentCount < currentLine.size() &&
                    (currentLine[indentCount] == ' ' || currentLine[indentCount] == '\t')) {
                    indentCount++;
                }
                std::string indent = currentLine.substr(0, indentCount);
                std::string remainder = currentLine.substr(cursorX);
                (*lines)[cursorY] = currentLine.substr(0, cursorX);
                lines->insert(lines->begin() + cursorY + 1, indent + remainder);

                cursorY++;
                cursorX = (int)indent.size();
                return;
            }
            if (key == '\t' || key == 9) {
                if (!activeSnippetPreview.empty()) {
                    TryExpandSnippet();
                    activeSnippetPreview = "";
                    return;
                }
                else if (!TryExpandSnippet()) {
                    (*lines)[cursorY].insert(cursorX, "    ");
                    cursorX += 4;
                }
                return;
            }
            if (key >= 32 && key <= 126) {
                (*lines)[cursorY].insert(cursorX, 1, (char)key);
                cursorX++;
                UpdateSnippetPreview();
            }
        }
        cursorY = std::max(0, std::min(cursorY, (int)lines->size() - 1));
        cursorX = std::max(0, std::min(cursorX, (int)(*lines)[cursorY].size()));

        if (cursorY < scroll) scroll = cursorY;
        if (cursorY >= scroll + height) scroll = cursorY - height + 1;
    }

    void LargeTextInput::HandleInput(InputType input) {
        if (focused && input == InputType::Enter) {
            isWriting = true;
        }
    }

    void LargeTextInput::Draw(std::ostream& buffer, int px, int py) {
        if (!lines) return;
        int viewHeight = height - 1;
        std::vector<std::string> pLines;
        if (!activeSnippetPreview.empty()) {
            std::stringstream ss(activeSnippetPreview);
            std::string pl;
            while (std::getline(ss, pl, '\n')) {
                pLines.push_back(pl);
            }
        }
        int extraLines = pLines.empty() ? 0 : (int)pLines.size() - 1;

        if (cursorY < scroll) {
            scroll = cursorY;
        }
        else if (cursorY >= scroll + viewHeight) {
            scroll = cursorY - viewHeight + 1;
        }

        int maxScroll = std::max(0, (int)lines->size() + extraLines - viewHeight);
        scroll = std::max(0, std::min(scroll, maxScroll));
        std::string bg = parent->Palette.Body;
        int totalLines = (int)lines->size();
        size_t lineNumberWidth = std::to_string(std::max(1, totalLines + extraLines)).size() + 2;
        size_t textWidth = width - lineNumberWidth;

        if (cursorX < scrollX) {
            scrollX = cursorX;
        }
        else if (cursorX >= scrollX + textWidth) {
            scrollX = cursorX - textWidth + 1;
        }

        scrollX = std::max(0, scrollX);
        bool inMultiLineComment = IsInMultiLineComment(scroll - 1);
        int selStartY = std::min(visualAnchorY, cursorY);
        int selEndY = std::max(visualAnchorY, cursorY);
        int selStartX = (visualAnchorY < cursorY) ? visualAnchorX : (visualAnchorY > cursorY ? cursorX : std::min(visualAnchorX, cursorX));
        int selEndX = (visualAnchorY < cursorY) ? cursorX : (visualAnchorY > cursorY ? visualAnchorX : std::max(visualAnchorX, cursorX));
        std::string dimColor = "\033[38;2;110;110;110m";

        for (int i = 0; i < viewHeight; ++i) {
            int screenRowIndex = scroll + i;
            buffer << "\033[" << (py + y + i) << ";" << (px + x) << "H" << bg;
            if (!activeSnippetPreview.empty() && screenRowIndex >= snippetPreviewLine && screenRowIndex <= snippetPreviewLine + extraLines) {
                std::string lineNum = std::to_string(snippetPreviewLine + 1);
                buffer << "\033[38;2;120;120;120m";
                buffer << std::string(lineNumberWidth - lineNum.size(), ' ') << lineNum;
                buffer << bg;
                int previewIdx = screenRowIndex - snippetPreviewLine;
                std::string previewLineText = pLines[previewIdx];
                if (previewIdx == 0) {
                    const std::string& fullLine = (*lines)[snippetPreviewLine];
                    std::string prefix = fullLine.substr(0, cursorX);
                    std::string suffix = fullLine.substr(cursorX);
                    buffer << "\033[38;2;255;255;255m" << prefix;
                    buffer << dimColor << previewLineText;
                    buffer << "\033[38;2;255;255;255m" << suffix << bg;
                }
                else {
                    buffer << dimColor << previewLineText << bg;
                }
            }
            else {
                int fileLineIndex = screenRowIndex;
                if (!activeSnippetPreview.empty() && screenRowIndex > snippetPreviewLine + extraLines) {
                    fileLineIndex -= extraLines;
                }
                if (fileLineIndex < totalLines) {
                    std::string lineNum = std::to_string(fileLineIndex + 1);
                    buffer << "\033[38;2;120;120;120m";
                    buffer << std::string(lineNumberWidth - lineNum.size(), ' ') << lineNum;
                    buffer << bg;

                    const std::string& fullLine = (*lines)[fileLineIndex];

                    if (mode == VISUAL) {
                        for (int col = 0; col < (int)textWidth; ++col) {
                            int realCol = scrollX + col;
                            if (realCol < (int)fullLine.size()) {
                                char ch = fullLine[realCol];
                                bool inVisualRange = (fileLineIndex > selStartY || (fileLineIndex == selStartY && realCol >= selStartX)) &&
                                    (fileLineIndex < selEndY || (fileLineIndex == selEndY && realCol <= selEndX));

                                if (inVisualRange) {
                                    buffer << "\033[7m" << ch << "\033[27m" << bg;
                                }
                                else {
                                    buffer << "\033[38;2;255;255;255m" << ch;
                                }
                            }
                            else {
                                buffer << " ";
                            }
                        }
                    }
                    else if (highligh) {
                        std::string visible = (int)fullLine.size() > scrollX ? fullLine.substr(scrollX) : "";
                        HighlightLine(buffer, visible, textWidth, bg, inMultiLineComment);
                    }
                    else {
                        std::string visible = (int)fullLine.size() > scrollX ? fullLine.substr(scrollX) : "";
                        buffer << "\033[38;2;255;255;255m" << bg;
                        std::string toRender = visible.substr(0, textWidth);
                        buffer << toRender;
                        if ((int)toRender.size() < textWidth) {
                            buffer << std::string(textWidth - toRender.size(), ' ');
                        }
                    }

                    if (isWriting && fileLineIndex == cursorY && mode != VISUAL && activeSnippetPreview.empty()) {
                        if (cursorX >= scrollX && cursorX < scrollX + textWidth) {
                            char ch = (cursorX < (int)fullLine.size()) ? fullLine[cursorX] : ' ';
                            buffer << "\033[" << (py + y + i) << ";"
                                << (px + x + lineNumberWidth + (cursorX - scrollX)) << "H";
                            buffer << "\033[38;2;255;255;255;48;2;0;0;0m" << ch << bg;
                        }
                    }
                }
                else {
                    buffer << "\033[38;2;80;80;80m" << std::string(lineNumberWidth - 1, ' ') << "~" << bg;
                    buffer << std::string(textWidth, ' ');
                }
            }
        }

        buffer << "\033[" << (py + y + viewHeight) << ";" << (px + x) << "H";
        if (isWriting) {
            if (mode == INSERT) buffer << "-- INSERT --";
            else if (mode == VISUAL) buffer << "-- VISUAL --";
            else buffer << "-- COMMAND --";
        }
        else {
            buffer << (focused ? "> [Press ENTER to edit]" : "  [Inactive]");
        }

        int statusLen = 1 + (isWriting ? (mode == INSERT ? 12 : (mode == VISUAL ? 12 : 13)) : 23);
        buffer << std::string(std::max(0, width - statusLen), ' ');
        buffer << "\033[0m";
        if (!lines) {}
        else {
            GenerateFunctionSnippets();
        }
    }

    void LargeTextInput::RegisterSnippet(const std::string& trigger, const std::string& body) {
        snippets[trigger] = body;
    }

    bool LargeTextInput::TryExpandSnippet() {
        if (lines->empty() || cursorY >= lines->size()) return false;

        std::string& currentLine = (*lines)[cursorY];
        int startX = cursorX;
        while (startX > 0 && (std::isalnum(currentLine[startX - 1]) || currentLine[startX - 1] == '#')) {
            startX--;
        }

        if (startX == cursorX) return false;

        std::string word = currentLine.substr(startX, cursorX - startX);
        auto it = snippets.find(word);

        if (it != snippets.end()) {
            std::string body = it->second;
            std::string suffix = currentLine.substr(cursorX);
            size_t indentEnd = 0;
            while (indentEnd < currentLine.size() && (currentLine[indentEnd] == '\t' || currentLine[indentEnd] == ' ')) {
                if (currentLine[indentEnd] == ' ' || currentLine[indentEnd] == '\t' || (unsigned char)currentLine[indentEnd] == 0xA0) {
                    indentEnd++;
                }
                else {
                    break;
                }
            }
            std::string lineIndent = currentLine.substr(0, indentEnd);

            currentLine.erase(startX);

            size_t s1Pos = body.find("$1");
            if (s1Pos != std::string::npos) {
                body.replace(s1Pos, 2, "");
            }
            size_t s0Pos = body.find("$0");
            if (s0Pos != std::string::npos) {
                body.replace(s0Pos, 2, "");
            }

            std::vector<std::string> snippetLines;
            size_t pos = 0;
            size_t nextPos = 0;
            while ((nextPos = body.find('\n', pos)) != std::string::npos) {
                snippetLines.push_back(body.substr(pos, nextPos - pos));
                pos = nextPos + 1;
            }
            snippetLines.push_back(body.substr(pos));
            if (snippetLines.empty()) return false;
            currentLine += snippetLines[0];
            for (size_t i = 1; i < snippetLines.size(); ++i) {
                lines->insert(lines->begin() + cursorY + i, lineIndent + snippetLines[i]);
            }

            if (!suffix.empty()) {
                (*lines)[cursorY + snippetLines.size() - 1] += suffix;
            }

            if (s1Pos != std::string::npos) {
                int lineOffset = 0;
                int colOffset = startX;
                for (size_t i = 0; i < s1Pos; ++i) {
                    if (body[i] == '\n') {
                        lineOffset++;
                        colOffset = lineIndent.size();
                    }
                    else {
                        colOffset++;
                    }
                }
                cursorY += lineOffset;
                cursorX = colOffset;
            }
            else {
                cursorY += snippetLines.size() - 1;
                cursorX = (*lines)[cursorY].size() - suffix.size();
            }

            return true;
        }

        return false;
    }

    void LargeTextInput::GenerateFunctionSnippets() {
        if (!lines) return;
        for (const std::string& line : *lines) {
            size_t openParen = line.find('(');
            size_t closeParen = line.rfind(')');
            size_t semi = line.rfind(';');
            size_t brace = line.rfind('{');
            if (openParen == std::string::npos || closeParen == std::string::npos || openParen >= closeParen)
                continue;
            if (semi == std::string::npos && brace == std::string::npos)
                continue;
            std::string prefixPart = line.substr(0, openParen);
            size_t endTrim = prefixPart.find_last_not_of(" \t");
            if (endTrim == std::string::npos) continue;
            prefixPart = prefixPart.substr(0, endTrim + 1);
            size_t lastSpace = prefixPart.rfind(' ');
            std::string funcName = "";

            if (lastSpace == std::string::npos) {
                funcName = prefixPart;
            }
            else {
                funcName = prefixPart.substr(lastSpace + 1);
            }
            if (funcName.empty() || !isalpha(funcName[0])) continue;
            if (funcName == "if" || funcName == "for" || funcName == "while" || funcName == "switch" || funcName == "catch")
                continue;
            std::string trigger = (funcName.length() > 3) ? funcName.substr(0, 3) : funcName;
            std::string body = funcName + "($1);";
            RegisterSnippet(trigger, body);
        }
    }
    void LargeTextInput::createCppSnippets() {

        keywords = {
            "const", "static", "volatile", "mutable", "nullptr", "constexpr", "inline",
            "class", "struct", "union", "enum", "public", "private", "protected", "virtual",
            "override", "final", "friend", "explicit", "this", "operator", "typename", "template",
            "if", "else", "switch", "case", "default", "return", "for", "while", "do",
            "break", "continue", "goto", "try", "catch", "throw", "noexcept",
            "and", "or", "not", "new", "delete", "sizeof", "decltype", "typeid",
            "static_cast", "dynamic_cast", "const_cast", "reinterpret_cast",
            "using", "namespace", "import", "export", "module", "std", "true", "false", "auto"
        };

        types = {
            "void", "std::nullptr_t", "bool", "char", "wchar_t",
            "char16_t", "char32_t", "short", "int",
            "long", "float", "double", "signed", "unsigned",
            "int8_t", "int16_t", "int32_t", "int64_t",
            "uint8_t", "uint16_t", "uint32_t", "uint64_t",
            "int_least8_t", "int_least16_t", "int_least32_t", "int_least64_t",
            "uint_least8_t", "uint_least16_t", "uint_least32_t", "uint_least64_t",
            "int_fast8_t", "int_fast16_t", "int_fast32_t", "int_fast64_t",
            "uint_fast8_t", "uint_fast16_t", "uint_fast32_t", "uint_fast64_t",
            "intmax_t", "uintmax_t", "size_t", "string", "vector"
        };

        RegisterSnippet("for", "for (int i = 0; i < $1; ++i) {\n    \n}");
        RegisterSnippet("if", "if ($1) {\n    \n}");
        RegisterSnippet("elseif", "else if ($1) {\n    \n}");
        RegisterSnippet("else", "else {\n    \n}");
        RegisterSnippet("while", "while ($1) {\n    \n}");
        RegisterSnippet("try", "try {\n    $1\n} catch (const std::exception& e) {\n    std::cerr << e.what() << '\\n';\n    \n}");
        RegisterSnippet("switch", "switch ($1) {\n    default:\n    break;\n}");

        RegisterSnippet("std", "std::$1");
        RegisterSnippet("class", "class $1 {\nprivate:\n    \npublic:\n    \n};");
        RegisterSnippet("struct", "struct $1 {\npublic:\n    \nprivate:\n    \n};");
        RegisterSnippet("enum", "enum class $1 {\n    \n};");
        RegisterSnippet("templ", "template <typename $1>");
        RegisterSnippet("namespace", "namespace $1 {\n\n}");
        RegisterSnippet("using", "using $1 = ;");

        RegisterSnippet("bool", "bool $1 = false;");
        RegisterSnippet("int", "int $1 = 0;");
        RegisterSnippet("size", "size_t $1 = 0;");
        RegisterSnippet("float", "float $1 = 0;");
        RegisterSnippet("double", "double $1 = 0;");
        RegisterSnippet("char", "char $1 = \'\';");
        RegisterSnippet("str", "std::string $1 = \"\";");
        RegisterSnippet("vector", "std::vector<$1> ;");

        RegisterSnippet("vfunc", "void $1() {\n    \n}");
        RegisterSnippet("bfunc", "bool $1() {\n    return true;\n}");
        RegisterSnippet("ifunc", "int $1() {\n    return 0;\n}");
        RegisterSnippet("cfunc", "char $1() {\n    return \' \';\n}");
        RegisterSnippet("strfunc", "std::string $1() {\n    return \"\";\n}");

        RegisterSnippet("#def", "#define $1");
        RegisterSnippet("#inc", "#include $1");
        RegisterSnippet("#ifdef", "#ifdef $1\n\n#endif");
        RegisterSnippet("#ifndef", "#ifndef $1\n\n#endif");
    }

}