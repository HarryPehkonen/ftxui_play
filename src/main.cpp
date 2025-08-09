#include <ftxui/component/captured_mouse.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

using namespace ftxui;

int main() {
    int x = 10, y = 5;

    auto component = CatchEvent(Renderer([&] {
        Elements rows;
        for (int row = 0; row < 10; ++row) {
            Elements line;
            for (int col = 0; col < 20; ++col) {
                if (row == y && col == x) {
                    line.push_back(text("X") | color(Color::Red) | bold);
                } else {
                    line.push_back(text(" "));
                }
            }
            rows.push_back(hbox(std::move(line)));
        }
        return vbox(std::move(rows)) | border | center;
    }), [&](Event event) {
        if (event == Event::ArrowLeft && x > 0) {
            x--;
            return true;
        }
        if (event == Event::ArrowRight && x < 19) {
            x++;
            return true;
        }
        if (event == Event::ArrowUp && y > 0) {
            y--;
            return true;
        }
        if (event == Event::ArrowDown && y < 9) {
            y++;
            return true;
        }
        if (event == Event::Character('q') || event == Event::Character('Q')) {
            auto screen = ScreenInteractive::Active();
            screen->ExitLoopClosure()();
            return true;
        }
        return false;
    });

    auto screen = ScreenInteractive::Fullscreen();
    screen.Loop(component);

    return 0;
}