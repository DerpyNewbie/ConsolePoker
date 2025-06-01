#pragma once

#include <string>

class WindowDrawer
{
    static std::string m_input_buffer_;
    std::string m_title_;
    size_t m_width_, m_height_;
public:
    char* screen_buffer_;

    explicit WindowDrawer(size_t width, size_t height, std::string title = "");

    ~WindowDrawer();

    [[nodiscard]] size_t GetWidth() const;;

    [[nodiscard]] size_t GetHeight() const;;

    void Resize(size_t width, size_t height);

    void Write(size_t x, size_t y, const std::string& text);

    void Write(size_t x, size_t y, const WindowDrawer* window, bool outline = true) const;

    void WriteRect(size_t x, size_t y, size_t offset_width, size_t offset_height) const;

    void WriteLine(size_t x, size_t y, const char* str, size_t str_len) const;

    void WriteChar(size_t x, size_t y, char c) const;

    [[nodiscard]] char GetChar(size_t x, size_t y) const;

    void ClearAndDraw() const;

    void ClearBuffer() const;

    void PushUp() const;

    void PushDown() const;

    void PushLeft() const;

    void PushRight() const;

    void Push(size_t x, size_t y) const;

    void ReversePush(size_t x, size_t y) const;

    static void ClearScreen();

    static std::string AwaitUserInput(const std::string& name, const std::string& options, int len = 1);
};

class TextWindowDrawer : public WindowDrawer
{
public:
    enum class EPushDirection
    {
        kUp,
        kDown
    };

    size_t line = 0;
    size_t pos = 0;
    std::string text_buffer;
    EPushDirection direction;

    explicit TextWindowDrawer(const int width, const int height, const EPushDirection dir)
        : WindowDrawer(width, height), direction(dir)
    {
        switch (dir)
        {
        case EPushDirection::kUp:
            line = 0;
            break;
        case EPushDirection::kDown:
            line = height - 1;
            break;
        }
    }

    void AddLine(const std::string& text);

    void FeedNewLine();

    void FeedLine();

    char FeedChar();

    void FeedAll();

    void FeedChar(char c);

    void Update(int count = 1);

    [[nodiscard]] bool IsAnimating() const;
};
