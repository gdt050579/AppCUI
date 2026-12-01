// Utils::String: Set / Add functions replace or extend the content as documented. No terminal needed.
// Exit code 0 = all passed.

#include "AppCUI.hpp"

#include <cstdio>
#include <string_view>

using namespace AppCUI::Utils;

static int failures = 0;
#define CHECK_TRUE(cond)                                                                                                \
    do                                                                                                                   \
    {                                                                                                                    \
        if (!(cond))                                                                                                     \
        {                                                                                                                \
            std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #cond);                                                \
            failures++;                                                                                                  \
        }                                                                                                                \
    } while (0)

static bool Is(const String& s, std::string_view expected)
{
    return s.Len() == expected.size() && std::string_view(s.GetText(), s.Len()) == expected;
}

static void SetCharsReplacesTheContent()
{
    String s;
    CHECK_TRUE(s.Set("abcdef"));
    // SetChars replaces the text: before, the size grew by `count` and the old characters stayed after the new ones
    CHECK_TRUE(s.SetChars('x', 2));
    CHECK_TRUE(Is(s, "xx"));
    CHECK_TRUE(s.SetChars('-', 5));
    CHECK_TRUE(Is(s, "-----"));
    CHECK_TRUE(s.Add("ab"));
    CHECK_TRUE(Is(s, "-----ab"));
    CHECK_TRUE(!s.SetChars('y', 0)); // rejected, the content stays
    CHECK_TRUE(Is(s, "-----ab"));
}

static void AddCharsExtendsTheContent()
{
    String s;
    CHECK_TRUE(s.Set("ab"));
    CHECK_TRUE(s.AddChars('.', 3));
    CHECK_TRUE(Is(s, "ab..."));
}

int main()
{
    SetCharsReplacesTheContent();
    AddCharsExtendsTheContent();
    if (failures == 0)
        std::printf("All string tests passed\n");
    return failures == 0 ? 0 : 1;
}
