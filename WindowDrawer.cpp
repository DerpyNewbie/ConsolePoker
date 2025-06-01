#pragma once
#include "WindowDrawer.h"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <iomanip>

std::string WindowDrawer::m_input_buffer_;

void WindowDrawer::ClearAndDraw() const
{
    std::stringstream ss;

    ss << '+';
    for (size_t i = 0; i < m_width_; ++i)
    {
        ss << (i - 1 < m_title_.length() ? m_title_.at(i - 1) : '-');
    }
    ss << "+\n";

    for (int y = 0; y < m_height_; y++)
    {
        ss << '|';
        for (int x = 0; x < m_width_; x++)
        {
            ss << GetChar(x, y);
        }
        ss << "|\n";
    }

    ss << '+';
    for (int i = 0; i < m_width_; ++i)
    {
        ss << '-';
    }
    ss << '+' << "\n";

    ClearScreen();
    std::cout.write(ss.str().c_str(), ss.str().length());
    //    std::cout << ss.str();
}

void WindowDrawer::ClearBuffer() const
{
    for (int i = 0; i < m_width_ * m_height_; i++)
    {
        screen_buffer_[i] = ' ';
    }
}

void WindowDrawer::Write(const size_t x, const size_t y, const std::string& text)
{
    const auto newline_pos = text.find('\n');
    if (newline_pos == std::string::npos)
    {
        WriteLine(x, y, text.c_str(), text.length());
        return;
    }

    auto line = text.substr(0, newline_pos);
    WriteLine(x, y, line.c_str(), line.length());
    Write(x, y + 1, text.substr(newline_pos + 1, text.length() - 1));
}

void WindowDrawer::WriteLine(const size_t x, const size_t y, const char* str, size_t str_len) const
{
    if (x + str_len < 0) return; // clip far left
    // TODO: clip near left
    if (x + str_len >= m_width_) str_len -= (x + str_len) - m_height_; // clip far/near right

    for (int i = 0; i < str_len; ++i)
    {
        WriteChar(x + i, y, str[i]);
    }
}

void WindowDrawer::WriteChar(const size_t x, const size_t y, const char c) const
{
    if (x < 0 || x >= m_width_) return;
    if (y < 0 || y >= m_height_) return;

    screen_buffer_[x + (y * m_width_)] = c;
}

char WindowDrawer::GetChar(const size_t x, const size_t y) const
{
    if (x < 0 || x >= m_width_) return ' ';
    if (y < 0 || y >= m_height_) return ' ';

    return screen_buffer_[x + (y * m_width_)];
}

WindowDrawer::WindowDrawer(const size_t width, const size_t height, std::string title) : m_title_(std::move(title)), m_width_(width), m_height_(height)
{
    screen_buffer_ = new char[width * height];
    ClearBuffer();
}
WindowDrawer::~WindowDrawer()
{
    delete[] screen_buffer_;
}
size_t WindowDrawer::GetWidth() const { return m_width_; }
size_t WindowDrawer::GetHeight() const { return m_height_; }

void WindowDrawer::Write(const size_t x, const size_t y, const WindowDrawer* window, const bool outline) const
{
    for (size_t dy = 0; dy < window->m_height_; ++dy)
    {
        for (size_t dx = 0; dx < window->m_width_; ++dx)
        {
            WriteChar(x + dx, y + dy, window->GetChar(dx, dy));
        }
    }

    if (!outline) return;
    WriteRect(x - 1, y - 1, window->m_width_, window->m_height_);
    for (size_t i = 0; i < window->m_width_ && i < window->m_title_.length(); ++i)
    {
        WriteChar(x + 1 + i, y - 1, window->m_title_[i]);
    }
}

void WindowDrawer::ClearScreen()
{
#if defined(WIN32) || defined(WIN64) || defined(WINNT)
    system("cls");
#elif defined(LINUX)
    system("clear");
#endif
}

std::string WindowDrawer::AwaitUserInput(const std::string& name, const std::string& options, int len)
{
    std::cin.clear();
    std::cout << name << " is waiting for your input... OPTIONS: " << options << "\n";
    std::cout << "> " << std::flush;

    if (m_input_buffer_.empty())
    {
        std::string result;
        std::cin >> result;
        m_input_buffer_ = result;
    }

    auto sub_len = std::min(len, static_cast<int>(m_input_buffer_.length()));
    auto input = m_input_buffer_.substr(0, sub_len);
    m_input_buffer_ = m_input_buffer_.substr(sub_len, std::string::npos);

    return input;
}

void WindowDrawer::Resize(const size_t width, const size_t height)
{
    if (width == m_width_ && height == m_height_) return;

    delete[] screen_buffer_;
    screen_buffer_ = nullptr;

    screen_buffer_ = new char[width * height];
    m_width_ = width;
    m_height_ = height;
    ClearBuffer();
}

void WindowDrawer::PushUp() const
{
    Push(0, 1);
}

void WindowDrawer::PushDown() const
{
    ReversePush(0, -1);
}

void WindowDrawer::PushLeft() const
{
    Push(1, 0);
}

void WindowDrawer::PushRight() const
{
    ReversePush(-1, 0);
}

void WindowDrawer::Push(const size_t x, const size_t y) const
{
    for (size_t dy = 0; dy < GetHeight(); ++dy)
    {
        for (size_t dx = 0; dx < GetWidth(); ++dx)
        {
            WriteChar(dx, dy, GetChar(dx + x, dy + y));
        }
    }
}

void WindowDrawer::ReversePush(const size_t x, const size_t y) const
{
    for (size_t dy = GetHeight() - 1; dy > 0; --dy)
    {
        for (size_t dx = GetWidth() - 1; dx > 0; --dx)
        {
            WriteChar(dx, dy, GetChar(dx + x, dy + y));
        }
    }
}

void WindowDrawer::WriteRect(const size_t x, const size_t y, const size_t width, const size_t height) const
{
    const size_t offset_width = width + 1, offset_height = height + 1;

    WriteChar(x, y, '+');
    WriteChar(x + offset_width, y, '+');
    WriteChar(x + offset_width, y + offset_height, '+');
    WriteChar(x, y + offset_height, '+');

    for (size_t dx = 1; dx < offset_width; ++dx)
    {
        WriteChar(x + dx, y, '-');
        WriteChar(x + dx, y + offset_height, '-');
    }

    for (size_t dy = 1; dy < offset_height; ++dy)
    {
        WriteChar(x, y + dy, '|');
        WriteChar(x + offset_width, y + dy, '|');
    }
}

void TextWindowDrawer::AddLine(const std::string& text)
{
    text_buffer += text + "\n";
}

void TextWindowDrawer::Update(int count)
{
    if (count <= 0) return;
    FeedChar();
    Update(count - 1);
}

bool TextWindowDrawer::IsAnimating() const
{
    return !text_buffer.empty();
}

void TextWindowDrawer::FeedNewLine()
{
    pos = 0;

    switch (direction)
    {
    case EPushDirection::kUp:
        ++line;
        if (GetHeight() <= line)
        {
            PushUp();
            line = GetHeight() - 1;
        }
        break;
    case EPushDirection::kDown:
        --line;
        if (line <= 0)
        {
            PushDown();
            line = 0;
        }
        break;
    }
}

void TextWindowDrawer::FeedLine()
{
    while (!text_buffer.empty() && FeedChar() != '\n');
}

char TextWindowDrawer::FeedChar()
{
    const auto front = text_buffer.front();
    if (front == '\n')
    {
        FeedNewLine();
    }
    else if (front != '\0')
    {
        FeedChar(front);
    }

    text_buffer.erase(text_buffer.begin());
    return front;
}

void TextWindowDrawer::FeedChar(const char c)
{
    WriteChar(pos++ + 1, line, c);
}

void TextWindowDrawer::FeedAll()
{
    while (IsAnimating()) FeedLine();
}
