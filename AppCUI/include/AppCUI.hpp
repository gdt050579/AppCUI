#pragma once

// Version MUST be in the following format <Major>.<Minor>.<Patch>
#define APPCUI_VERSION "1.261.0"

#include <filesystem>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>
#include <functional>
#include <string.h>
#include <cstring>
#include <initializer_list>
#include <cstdint>
#ifdef _MSC_VER
#    include <stdlib.h>
#endif

// https://en.cppreference.com/w/cpp/feature_test
#if defined(__has_cpp_attribute)
#    define HAS_CPP_ATTR(attr) __has_cpp_attribute(attr)
#else
#    define HAS_CPP_ATTR (0)
#endif

#define NODISCARD_CPP17 201603L
#define NODISCARD_CPP19 201907L
#if HAS_CPP_ATTR(nodiscard) == NODISCARD_CPP17
#    define NODISCARD(msg) [[nodiscard]]
#elif HAS_CPP_ATTR(nodiscard) == NODISCARD_CPP19
#    define NODISCARD(msg) [[nodiscard(msg)]]
#else
#    define NODISCARD(msg)
#endif

#ifdef BUILD_AS_DYNAMIC_LIB
#    ifdef BUILD_FOR_WINDOWS
#        define EXPORT __declspec(dllexport)
#    else
#        define EXPORT
#    endif
#else
#    define EXPORT
#endif

#ifndef NDEBUG
#    define ENABLE_LOGGING
#endif

#ifdef ENABLE_LOGGING
#    define ASSERT(c, error)                                                                                           \
        {                                                                                                              \
            if (!(c))                                                                                                  \
            {                                                                                                          \
                AppCUI::Log::Report(AppCUI::Log::Severity::Fatal, __FILE__, __FUNCTION__, #c, __LINE__, "%s", error);  \
                throw error;                                                                                           \
            }                                                                                                          \
        }
#    define CHECK(c, returnValue, format, ...)                                                                         \
        {                                                                                                              \
            if (!(c))                                                                                                  \
            {                                                                                                          \
                AppCUI::Log::Report(                                                                                   \
                      AppCUI::Log::Severity::Error, __FILE__, __FUNCTION__, #c, __LINE__, format, ##__VA_ARGS__);      \
                return (returnValue);                                                                                  \
            }                                                                                                          \
        }
#    define CHECKRET(c, format, ...)                                                                                   \
        {                                                                                                              \
            if (!(c))                                                                                                  \
            {                                                                                                          \
                AppCUI::Log::Report(                                                                                   \
                      AppCUI::Log::Severity::Error, __FILE__, __FUNCTION__, #c, __LINE__, format, ##__VA_ARGS__);      \
                return;                                                                                                \
            }                                                                                                          \
        }
#    define CHECKBK(c, format, ...)                                                                                    \
        {                                                                                                              \
            if (!(c))                                                                                                  \
            {                                                                                                          \
                AppCUI::Log::Report(                                                                                   \
                      AppCUI::Log::Severity::Error, __FILE__, __FUNCTION__, #c, __LINE__, format, ##__VA_ARGS__);      \
                break;                                                                                                 \
            }                                                                                                          \
        }
#    define RETURNERROR(returnValue, format, ...)                                                                      \
        {                                                                                                              \
            AppCUI::Log::Report(                                                                                       \
                  AppCUI::Log::Severity::Error, __FILE__, __FUNCTION__, "", __LINE__, format, ##__VA_ARGS__);          \
            return (returnValue);                                                                                      \
        }
#    define NOT_IMPLEMENTED(returnValue, ...)                                                                          \
        {                                                                                                              \
            AppCUI::Log::Report(                                                                                       \
                  AppCUI::Log::Severity::Warning,                                                                      \
                  __FILE__,                                                                                            \
                  __FUNCTION__,                                                                                        \
                  "",                                                                                                  \
                  __LINE__,                                                                                            \
                  "Current function/method is not implemented under current OS",                                       \
                  ##__VA_ARGS__);                                                                                      \
            return (returnValue);                                                                                      \
        }
#    define LOG_INFO(format, ...)                                                                                      \
        AppCUI::Log::Report(                                                                                           \
              AppCUI::Log::Severity::Information, __FILE__, __FUNCTION__, "", __LINE__, format, ##__VA_ARGS__);
#    define LOG_WARNING(format, ...)                                                                                   \
        AppCUI::Log::Report(                                                                                           \
              AppCUI::Log::Severity::Warning, __FILE__, __FUNCTION__, "", __LINE__, format, ##__VA_ARGS__);
#    define LOG_ERROR(format, ...)                                                                                     \
        AppCUI::Log::Report(AppCUI::Log::Severity::Error, __FILE__, __FUNCTION__, "", __LINE__, format, ##__VA_ARGS__);
#else
inline void Unused(...)
{
}
#    define ASSERT(c, error)                                                                                           \
        {                                                                                                              \
            if (!(c))                                                                                                  \
            {                                                                                                          \
                throw(error);                                                                                          \
            }                                                                                                          \
        }
#    define CHECK(c, returnValue, format, ...)                                                                         \
        {                                                                                                              \
            if (!(c))                                                                                                  \
            {                                                                                                          \
                return (returnValue);                                                                                  \
            }                                                                                                          \
        }
#    define CHECKRET(c, format, ...)                                                                                   \
        {                                                                                                              \
            if (!(c))                                                                                                  \
                return;                                                                                                \
        }
#    define RETURNERROR(returnValue, format, ...)                                                                      \
        {                                                                                                              \
            return (returnValue);                                                                                      \
        }
#    define CHECKBK(c, format, ...)                                                                                    \
        if (!(c))                                                                                                      \
            break;
#    define NOT_IMPLEMENTED(returnValue, ...)                                                                          \
        {                                                                                                              \
            return (returnValue);                                                                                      \
        }
#    define LOG_INFO(format, ...) Unused(format, ##__VA_ARGS__);
#    define LOG_WARNING(format, ...)
#    define LOG_ERROR(format, ...)
#endif

#define ADD_FLAG_OPERATORS(type, basic_type)                                                                           \
    inline constexpr type operator|(const type f1, const type f2)                                                      \
    {                                                                                                                  \
        return static_cast<type>(static_cast<basic_type>(f1) | static_cast<basic_type>(f2));                           \
    }                                                                                                                  \
    inline constexpr basic_type operator|(const basic_type f1, const type f2)                                          \
    {                                                                                                                  \
        return static_cast<basic_type>(f1) | static_cast<basic_type>(f2);                                              \
    }                                                                                                                  \
    inline constexpr basic_type operator|(const type f1, const basic_type f2)                                          \
    {                                                                                                                  \
        return static_cast<basic_type>(f1) | static_cast<basic_type>(f2);                                              \
    }                                                                                                                  \
    inline constexpr type operator&(const type f1, const type f2)                                                      \
    {                                                                                                                  \
        return static_cast<type>(static_cast<basic_type>(f1) & static_cast<basic_type>(f2));                           \
    }                                                                                                                  \
    inline constexpr type operator&(const basic_type f1, const type f2)                                                \
    {                                                                                                                  \
        return static_cast<type>(static_cast<basic_type>(f1) & static_cast<basic_type>(f2));                           \
    }                                                                                                                  \
    inline constexpr type operator&(const type f1, const basic_type f2)                                                \
    {                                                                                                                  \
        return static_cast<type>(static_cast<basic_type>(f1) & static_cast<basic_type>(f2));                           \
    }                                                                                                                  \
    inline constexpr bool operator&&(const type f1, const basic_type f2)                                               \
    {                                                                                                                  \
        return ((static_cast<basic_type>(f1) & static_cast<basic_type>(f2)) != 0);                                     \
    }                                                                                                                  \
    inline constexpr bool operator&&(const basic_type f1, const type f2)                                               \
    {                                                                                                                  \
        return ((static_cast<basic_type>(f1) & static_cast<basic_type>(f2)) != 0);                                     \
    }                                                                                                                  \
    inline constexpr type operator|=(type& f1, const type f2)                                                          \
    {                                                                                                                  \
        return f1 = static_cast<type>(static_cast<basic_type>(f1) | static_cast<basic_type>(f2));                      \
    }

#define ARRAY_LEN(x) std::extent<decltype(x)>::value

namespace AppCUI
{
// basic types
using uint64 = uint64_t;
using uint32 = uint32_t;
using uint16 = uint16_t;
using uint8  = uint8_t;
using int64  = int64_t;
using int32  = int32_t;
using int16  = int16_t;
using int8   = int8_t;
using char8  = char8_t;
using char16 = char16_t;

namespace StdIncludes
{
    using std::initializer_list;
    using std::optional;
    using std::string_view;
    using std::u16string_view;
    using std::u8string_view;
    using std::unique_ptr;
    using std::variant;
    using std::vector;
} // namespace StdIncludes

using namespace StdIncludes;

namespace Input
{
    enum class Key : uint32
    {
        None = 0,
        F1   = 1,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        Enter,
        Escape,
        Insert,
        Delete,
        Backspace,
        Tab,
        Left,
        Up,
        Down,
        Right,
        PageUp,
        PageDown,
        Home,
        End,
        Space,
        A,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        N0,
        N1,
        N2,
        N3,
        N4,
        N5,
        N6,
        N7,
        N8,
        N9,
        Count, // must be the last

        // Modifier flags
        Alt   = 0x1000,
        Ctrl  = 0x2000,
        Shift = 0x4000
    };
    enum class MouseButton : uint32
    {
        None          = 0,
        Left          = 0x01,
        Center        = 0x02,
        Right         = 0x04,
        DoubleClicked = 0x08,
    };
    enum class MouseWheel : uint32
    {
        None = 0,
        Up,
        Down,
        Left,
        Right
    };
    class EXPORT ModifierMap;
}; // namespace Input
namespace Controls
{
    enum class ControlStateFlags : uint32
    {
        None                        = 0,
        ProcessHoverStatus          = 1,
        ProcessCheckOrPressedStatus = 2,
        All                         = 3 /* Hover & CheckOrPressed */
    };
    enum class ControlState : uint32
    {
        Focused           = 0,
        Normal            = 1,
        Hovered           = 2,
        Inactive          = 3,
        PressedOrSelected = 4
    };
}; // namespace Controls
namespace Graphics
{
    enum class Color : uint8
    {
        Black       = 0x00,
        DarkBlue    = 0x01,
        DarkGreen   = 0x02,
        Teal        = 0x03,
        DarkRed     = 0x04,
        Magenta     = 0x05,
        Olive       = 0x06,
        Silver      = 0x07,
        Gray        = 0x08,
        Blue        = 0x09,
        Green       = 0x0A,
        Aqua        = 0x0B,
        Red         = 0x0C,
        Pink        = 0x0D,
        Yellow      = 0x0E,
        White       = 0x0F,
        Transparent = 0x10,
    };
    struct Size
    {
        uint32 Width, Height;
        inline Size() : Width(0), Height(0)
        {
        }
        inline Size(uint32 width, uint32 height) : Width(width), Height(height)
        {
        }
        inline void Set(uint32 width, uint32 height)
        {
            Width  = width;
            Height = height;
        }
        static EXPORT optional<Size> FromString(string_view text);
    };

    struct Point
    {
        int32 X, Y;
        inline Point() : X(0), Y(0)
        {
        }
        inline Point(int32 x, int32 y) : X(x), Y(y)
        {
        }
        inline void Set(int32 x, int32 y)
        {
            X = x;
            Y = y;
        }
    };

    inline bool operator==(const Point& lhs, const Point& rhs)
    {
        return lhs.X == rhs.X && lhs.Y == rhs.Y;
    }

    struct ColorPair
    {
        Color Foreground;
        Color Background;
    };
    constexpr ColorPair NoColorPair      = ColorPair{ Color::Transparent, Color::Transparent };
    constexpr ColorPair DefaultColorPair = ColorPair{ Color::White, Color::Black };

    constexpr uint32 OBJECT_COLOR_STATE_COUNT = 5;
    constexpr std::string_view OBJECT_COLOR_STATE_NAMES[OBJECT_COLOR_STATE_COUNT] = {
        "Focused", "Normal", "Hovered", "Inactive", "Pressed"
    };
    struct ObjectColorState
    {
        union
        {
            ColorPair StatesList[OBJECT_COLOR_STATE_COUNT];
            struct
            {
                ColorPair Focused, Normal, Hovered, Inactive, PressedOrSelected;
            };
        };
        ObjectColorState()
        {
        }

        inline void Set(
              ColorPair focused, ColorPair normal, ColorPair inactive, ColorPair hovered, ColorPair pressedOrSelected)
        {
            Focused           = focused;
            Normal            = normal;
            Inactive          = inactive;
            Hovered           = hovered;
            PressedOrSelected = pressedOrSelected;
        }
        inline void Set(ColorPair focused, ColorPair normal, ColorPair inactive, ColorPair hovered)
        {
            Focused           = focused;
            Normal            = normal;
            Inactive          = inactive;
            Hovered           = hovered;
            PressedOrSelected = focused;
        }
        inline void Set(ColorPair focused, ColorPair normal, ColorPair inactive)
        {
            Focused           = focused;
            Normal            = normal;
            Inactive          = inactive;
            Hovered           = normal;
            PressedOrSelected = focused;
        }
        inline void Set(ColorPair col)
        {
            Focused           = col;
            Normal            = col;
            Inactive          = col;
            Hovered           = col;
            PressedOrSelected = col;
        }
        inline void Set(Color focused, Color normal, Color inactive, Color hovered, Color backgroud)
        {
            Focused  = ColorPair{ focused, backgroud };
            Normal   = ColorPair{ normal, backgroud };
            Inactive = ColorPair{ inactive, backgroud };
            Hovered  = ColorPair{ hovered, backgroud };
        }
        inline void Set(Color focused, Color normal, Color inactive, Color backgroud)
        {
            Focused  = ColorPair{ focused, backgroud };
            Normal   = ColorPair{ normal, backgroud };
            Inactive = ColorPair{ inactive, backgroud };
            Hovered  = ColorPair{ normal, backgroud };
        }
        constexpr inline ColorPair GetColor(Controls::ControlState state) const
        {
            return this->StatesList[static_cast<uint32>(state)];
        }
    };

    class CustomColor
    {
      public:
        using VariantT = std::variant<ColorPair, ObjectColorState>;

        CustomColor() = default;
        CustomColor(ObjectColorState s) noexcept(std::is_nothrow_move_constructible_v<VariantT>)
            : variant_(std::move(s)) {}
        CustomColor(ColorPair c) noexcept(std::is_nothrow_move_constructible_v<VariantT>) : variant_(std::move(c)) {}

        CustomColor(const CustomColor&)                = default;
        CustomColor(CustomColor&&) noexcept            = default;
        CustomColor& operator=(const CustomColor&)     = default;
        CustomColor& operator=(CustomColor&&) noexcept = default;

        template <typename Visitor>
        decltype(auto) Visit(Visitor&& vis)
        {
            return std::visit(std::forward<Visitor>(vis), variant_);
        }

        template <typename Visitor>
        decltype(auto) Visit(Visitor&& vis) const
        {
            return std::visit(std::forward<Visitor>(vis), variant_);
        }

        bool IsColorState() const noexcept
        {
            return std::holds_alternative<ObjectColorState>(variant_);
        }
        bool IsColorPair() const noexcept
        {
            return std::holds_alternative<ColorPair>(variant_);
        }

        const ObjectColorState* TryGetColorState() const noexcept
        {
            return std::get_if<ObjectColorState>(&variant_);
        }
        const ColorPair* TryGetColorPair() const noexcept
        {
            return std::get_if<ColorPair>(&variant_);
        }

      private:
        VariantT variant_;
    };

    struct Character
    {
        union
        {
            struct
            {
                char16 Code;
                ColorPair Color;
            };
            uint32 PackedValue;
        };
        inline constexpr bool operator==(char value) const
        {
            return Code == value;
        }
        inline constexpr bool operator!=(char value) const
        {
            return Code != value;
        }
        inline constexpr bool operator==(char16 value) const
        {
            return Code == value;
        }
        inline constexpr bool operator!=(char16 value) const
        {
            return Code != value;
        }
        inline constexpr bool operator>(char value) const
        {
            return Code > value;
        }
        inline constexpr bool operator>(char16 value) const
        {
            return Code > value;
        }
        inline constexpr bool operator<(char value) const
        {
            return Code < value;
        }
        inline constexpr bool operator<(char16 value) const
        {
            return Code < value;
        }
        inline constexpr bool operator>=(char value) const
        {
            return Code >= value;
        }
        inline constexpr bool operator>=(char16 value) const
        {
            return Code >= value;
        }
        inline constexpr bool operator<=(char value) const
        {
            return Code <= value;
        }
        inline constexpr bool operator<=(char16 value) const
        {
            return Code <= value;
        }
        inline constexpr operator char16() const
        {
            return Code;
        }
    };
    class EXPORT CharacterBuffer;

    enum class CodePageID : uint32
    {
        DOS_437        = 0,
        Latin_1        = 1,
        PrintableAscii = 2,

        Custom = 0xFFFF
    };
    class EXPORT CodePage
    {
        const char16* table;
        CodePageID id;

      public:
        CodePage();
        CodePage(CodePageID id);
        ~CodePage();

        inline char16 operator[](uint8 index) const
        {
            return *(table + index);
        }
        inline operator CodePageID() const
        {
            return id;
        }
        bool operator=(const CodePageID id);
        bool SetCustomTranslation(char16 translationTable[256]);
        static string_view GetPropertyListValues();
        static string_view GetListValue();
        static string_view GetCodePageName(CodePageID id);
        static uint32 GetSupportedCodePagesCount();
    };
}; // namespace Graphics
} // namespace AppCUI

/// Character traits of Graphics::Character, required by Utils::CharacterView (std::basic_string_view<Character>).
/// libc++ 19+ (Emscripten, recent LLVM / Apple toolchains) no longer ships the generic std::char_traits<T>; this
/// specialization keeps the semantics of that generic template: characters compare by their code only (through the
/// implicit char16 conversion of Character), colors are ignored.
template <>
struct std::char_traits<AppCUI::Graphics::Character>
{
    using char_type = AppCUI::Graphics::Character;
    using int_type  = AppCUI::uint64; // wider than any packed character -> eof() never collides with a character

    static constexpr void assign(char_type& r, const char_type& a) noexcept
    {
        r = a;
    }
    static constexpr bool eq(const char_type& a, const char_type& b) noexcept
    {
        return a.Code == b.Code;
    }
    static constexpr bool lt(const char_type& a, const char_type& b) noexcept
    {
        return a.Code < b.Code;
    }
    static constexpr int compare(const char_type* a, const char_type* b, std::size_t count) noexcept
    {
        for (; count > 0; count--, a++, b++)
        {
            if (a->Code != b->Code)
                return a->Code < b->Code ? -1 : 1;
        }
        return 0;
    }
    static constexpr std::size_t length(const char_type* s) noexcept
    {
        std::size_t count = 0;
        while (s[count].Code != 0)
            count++;
        return count;
    }
    static constexpr const char_type* find(const char_type* s, std::size_t count, const char_type& a) noexcept
    {
        for (; count > 0; count--, s++)
        {
            if (s->Code == a.Code)
                return s;
        }
        return nullptr;
    }
    static char_type* move(char_type* dest, const char_type* src, std::size_t count) noexcept
    {
        if (count > 0)
            std::memmove(dest, src, count * sizeof(char_type));
        return dest;
    }
    static char_type* copy(char_type* dest, const char_type* src, std::size_t count) noexcept
    {
        if (count > 0)
            std::memcpy(dest, src, count * sizeof(char_type));
        return dest;
    }
    static char_type* assign(char_type* dest, std::size_t count, char_type a) noexcept
    {
        for (std::size_t index = 0; index < count; index++)
            dest[index] = a;
        return dest;
    }
    static int_type to_int_type(const char_type& c) noexcept
    {
        return c.PackedValue;
    }
    static char_type to_char_type(int_type value) noexcept
    {
        char_type c{};
        c.PackedValue = static_cast<AppCUI::uint32>(value);
        return c;
    }
    static constexpr bool eq_int_type(int_type a, int_type b) noexcept
    {
        return a == b;
    }
    static constexpr int_type eof() noexcept
    {
        return ~static_cast<int_type>(0);
    }
    static constexpr int_type not_eof(int_type value) noexcept
    {
        return value == eof() ? 0 : value;
    }
};

namespace AppCUI
{
namespace Utils
{
    class EXPORT String;
    using CharacterView = std::basic_string_view<Graphics::Character>;
    using ConstString   = variant<string_view, u8string_view, u16string_view, CharacterView>;

    template <typename T>
    class Reference;

    template <typename T>
    class Pointer : public unique_ptr<T>
    {
      public:
        Pointer(T* obj) : unique_ptr<T>(obj)
        {
        }
        inline operator T*()
        {
            return this->get();
        }
        inline Reference<T> ToReference() const
        {
            return this->get();
        }
    };

    class GenericRef
    {
        void* ptr;

      public:
        GenericRef(void* p) : ptr(p)
        {
        }
        template <typename T>
        Reference<T> ToReference()
        {
            return Reference<T>((T*) ptr);
        }
    };
    template <typename T>
    class Reference
    {
        T* ptr;

      public:
        Reference() : ptr(nullptr)
        {
        }
        Reference(T* obj) : ptr(obj)
        {
        }

        constexpr inline T* operator->()
        {
            return ptr;
        }
        constexpr inline operator T&()
        {
            return *ptr;
        }
        constexpr friend bool operator==(const Reference<T>& lhs, const void* rhs)
        {
            return lhs.ptr == rhs;
        }
        constexpr friend bool operator==(const void* lhs, const Reference<T>& rhs)
        {
            return lhs == rhs.ptr;
        }
        constexpr friend bool operator==(const Reference<T>& lhs, const Reference<T>& rhs)
        {
            return lhs.ptr == rhs.ptr;
        }
        constexpr friend bool operator!=(const Reference<T>& lhs, const void* rhs)
        {
            return lhs.ptr != rhs;
        }
        constexpr friend bool operator!=(const void* lhs, const Reference<T>& rhs)
        {
            return lhs != rhs.ptr;
        }
        constexpr friend bool operator!=(const Reference<T>& lhs, const Reference<T>& rhs)
        {
            return lhs.ptr != rhs.ptr;
        }
        constexpr inline void Reset()
        {
            ptr = nullptr;
        }
        constexpr inline bool IsValid() const
        {
            return ptr != nullptr;
        }

        template <typename C>
        constexpr inline Reference<C> ToBase()
        {
            return Reference<C>(this->ptr);
        }
        template <typename C>
        constexpr inline Reference<C> ToObjectRef()
        {
            return Reference<C>(dynamic_cast<C*>(this->ptr));
        }
        constexpr inline operator size_t()
        {
            return (size_t) (this->ptr);
        }
        inline GenericRef ToGenericRef() const
        {
            return GenericRef(this->ptr);
        }
    };

    using PropertyValueFlags = uint64;
    using PropertyValue      = variant<
          std::monostate,
          bool,
          char8,
          char16,
          uint8,
          uint16,
          uint32,
          uint64,
          int8,
          int16,
          int32,
          int64,
          float,
          double,
          string_view,
          u8string_view,
          u16string_view,
          CharacterView,
          Input::Key,
          Graphics::Size,
          Graphics::Color,
          Graphics::ColorPair>;
    enum class PropertyType : uint8
    {
        Boolean = 0,
        Char8,
        Char16,
        UInt8,
        UInt16,
        UInt32,
        UInt64,
        Int8,
        Int16,
        Int32,
        Int64,
        Float,
        Double,
        Ascii,
        UTF8,
        Unicode,
        CharacterView,
        Key,
        Size,
        Color,
        ColorPair,
        List,
        Flags,
        Custom
    };

    struct Property
    {
        uint32 id;
        string_view category, name, help;
        PropertyType type;
        bool isSerializable;
        ConstString values;

        Property(uint32 ID, string_view _category, string_view _name, PropertyType _type, bool _serializable = false)
            : id(ID), category(_category), name(_name), type(_type), isSerializable(_serializable)
        {
        }
        Property(
              uint32 ID,
              string_view _category,
              string_view _name,
              PropertyType _type,
              bool _serializable,
              const ConstString _values)
            : id(ID), category(_category), name(_name), type(_type), isSerializable(_serializable) , values(_values)
        {
        }
    };
    struct EXPORT PropertiesInterface
    {
        virtual ~PropertiesInterface() = default;
        virtual bool GetPropertyValue(uint32 propertyID, PropertyValue& value)                      = 0;
        virtual bool SetPropertyValue(uint32 propertyID, const PropertyValue& value, String& error) = 0;
        virtual void SetCustomPropertyValue(uint32 propertyID)                                      = 0;
        virtual bool IsPropertyValueReadOnly(uint32 propertyID)                                     = 0;
        virtual const vector<Property> GetPropertiesList()                                          = 0;
        virtual std::string_view GetCategoryNameForSerialization() const                            = 0;
        virtual bool AddCategoryBeforePropertyNameWhenSerializing() const                           = 0;
    };

    /// Non-owning, non-allocating reference to a callable (a light `std::function` for callbacks that do not outlive
    /// the call). Example:
    /// \code{.cpp}
    /// void f(FunctionRef<bool(int)> pred)
    /// {
    ///     pred(6);
    /// }
    /// int x     = 5;
    /// auto pred = [&x](int arg)
    /// {
    ///     x = arg + 1;
    ///     return x + arg == 10;
    /// };
    /// f(pred);
    /// \endcode
    template <typename Fn>
    class FunctionRef;

    template <typename Return, typename... Args>
    class FunctionRef<Return(Args...)>
    {
        using RawCallback = Return (*)(void*, Args...);

        RawCallback callback;
        void* data;

        template <typename Fn>
        static Return CallbackImpl(void* data, Args... args)
        {
            auto& fn = *reinterpret_cast<Fn*>(data);
            return fn(args...);
        }

      public:
        template <typename Fn>
        FunctionRef(Fn&& fn)
        {
            callback = CallbackImpl<std::remove_reference_t<Fn>>;
            data     = &fn;
        }

        Return operator()(Args... args) const
        {
            return callback(data, args...);
        }
    };

    template <typename T, size_t stackAllocated = 128>
    class PointerArrayStorage
    {
        static_assert(stackAllocated >= 1, "Expected a size bigger than one elements !");
        T* stack[stackAllocated];
        T** elements;
        size_t size;

      public:
        PointerArrayStorage(size_t elementsCount)
        {
            if (elementsCount <= stackAllocated)
                elements = stack;
            else
                elements = new T*[elementsCount];
            size = elementsCount;
        }
        ~PointerArrayStorage()
        {
            if (size > stackAllocated)
                delete[] elements;
            elements = nullptr;
            size     = 0;
        }
        inline size_t GetLength() const
        {
            return size;
        }
        inline T*& operator[](size_t index) const
        {
            return elements[index];
        }
        inline T** GetArray() const
        {
            return elements;
        }
        inline T** begin() const
        {
            return elements;
        }
        inline T** end() const
        {
            return elements + size;
        }
    };
} // namespace Utils
using Utils::ConstString;
namespace Application
{
    struct Config;
    class CommandBar;
}; // namespace Application
namespace Dialogs
{
    enum class Result : int32
    {
        None   = 0,
        Ok     = 1,
        Cancel = 2,
        Yes    = 3,
        No     = 4,
    };
}
namespace Utils
{
    enum class SortDirection : uint8
    {
        Ascendent  = 1,
        Descendent = 0
    };
    class EXPORT Array32
    {
        uint32* Data;
        uint32 Count, Allocated;

        bool Grow(uint32 newSize);

      public:
        Array32();
        ~Array32();
        void Destroy();

        bool Create(uint32 allocatedCount = 64);
        bool Create(uint32* vector, uint32 vectorSize, uint32 elementsCount = 0);
        bool Create(int32* vector, uint32 vectorSize, uint32 elementsCount = 0);

        inline uint32* GetUInt32Array() const
        {
            return Data;
        }
        inline int32* GetInt32Array() const
        {
            return (int32*) Data;
        }
        inline uint32 Len() const
        {
            return Count;
        }
        inline uint32 GetAllocatedSize() const
        {
            return Allocated & 0x7FFFFFFF;
        }

        inline void Clear()
        {
            Count = 0;
        }
        bool Reserve(uint32 newSize);
        bool Resize(uint32 newSize);
        bool Push(uint32 value);
        bool Push(int32 value);
        bool Insert(uint32 index, uint32 value);
        bool Insert(uint32 index, int32 value);
        bool Delete(uint32 start, uint32 size);
        bool Get(uint32 index, uint32& value);
        bool Get(uint32 index, int32& value);

        bool Sort(
              int32 (*compare)(int32 elem1, int32 elem2, void* Context),
              SortDirection direction,
              void* Context = nullptr);
        bool Sort(
              int32 (*compare)(uint32 elem1, uint32 elem2, void* Context),
              SortDirection direction,
              void* Context = nullptr);
    };

    class BufferView
    {
        const uint8* data;
        size_t length;

      public:
        BufferView() : data(nullptr), length(0)
        {
        }
        BufferView(const BufferView& bv) : data(bv.data), length(bv.length)
        {
        }
        BufferView(const void* ptr, size_t len) : data((const uint8*) ptr), length(len)
        {
        }
        BufferView(string_view txt) : data((const uint8*) txt.data()), length(txt.size())
        {
        }
        inline uint8 operator[](size_t index) const
        {
            return data[index];
        }
        inline BufferView& operator=(const BufferView& bv)
        {
            this->data   = bv.data;
            this->length = bv.length;
            return *this;
        }
        inline bool IsValid() const
        {
            return length > 0;
        }
        inline bool Empty() const
        {
            return length == 0;
        }
        inline size_t GetLength() const
        {
            return length;
        }
        inline const uint8* GetData() const
        {
            return data;
        }
        template <typename T>
        inline Reference<const T> GetObject(uint32 offset = 0) const
        {
            if (sizeof(T) + offset > length)
                return nullptr;
            return reinterpret_cast<const T*>(data + offset);
        }

        inline operator string_view() const
        {
            return string_view((const char*) data, length);
        }
        // iterators
        inline const uint8* begin() const
        {
            return data;
        }
        inline const uint8* end() const
        {
            return data + length;
        }
    };

    class EXPORT Buffer
    {
        uint8* data;
        size_t length;
        size_t allocated;

        size_t Add(const void* p, size_t size, uint32 times);

      public:
        ~Buffer();
        Buffer() : data(nullptr), length(0), allocated(0)
        {
        }
        Buffer(const Buffer& buf);

        Buffer(void*& ptr, size_t size)
        {
            data      = (uint8*) ptr;
            length    = size;
            allocated = size;
            ptr       = nullptr;
        }
        Buffer(char*& ptr, size_t size)
        {
            data      = (uint8*) ptr;
            length    = size;
            allocated = size;
            ptr       = nullptr;
        }
        Buffer(uint8*& ptr, size_t size)
        {
            data      = (uint8*) ptr;
            length    = size;
            allocated = size;
            ptr       = nullptr;
        }
        Buffer(Buffer&& buf) noexcept
        {
            data          = buf.data;
            length        = buf.length;
            allocated     = buf.allocated;
            buf.data      = nullptr;
            buf.length    = 0;
            buf.allocated = 0;
        }

        inline Buffer& operator=(Buffer&& b) noexcept
        {
            std::swap(data, b.data);
            std::swap(length, b.length);
            std::swap(allocated, b.allocated);
            return *this;
        }
        inline uint8& operator[](size_t index) const
        {
            return data[index];
        }
        inline operator BufferView() const
        {
            return BufferView((const void*) data, length);
        }
        inline operator string_view() const
        {
            return string_view((const char*) data, length);
        }
        inline bool IsValid() const
        {
            return length > 0;
        }
        inline size_t GetLength() const
        {
            return length;
        }
        inline size_t GetAllocatedSpace() const
        {
            return allocated;
        }
        inline uint8* GetData() const
        {
            return data;
        }
        template <typename T>
        inline Reference<T> GetObject(uint32 offset = 0)
        {
            if (sizeof(T) + offset > length)
                return nullptr;
            return reinterpret_cast<T*>(data + offset);
        }
        void Resize(size_t newSize);
        void Reserve(size_t newSize);

        // add
        inline size_t Add(const Buffer& b)
        {
            return Add(reinterpret_cast<const void*>(b.GetData()), b.GetLength(), 1);
        }
        inline size_t Add(BufferView b)
        {
            return Add(reinterpret_cast<const void*>(b.GetData()), b.GetLength(), 1);
        }
        inline size_t Add(string_view s)
        {
            return Add(reinterpret_cast<const void*>(s.data()), s.size(), 1);
        }
        inline size_t Add(u16string_view s)
        {
            return Add(reinterpret_cast<const void*>(s.data()), s.size() * 2, 1);
        }
        // add multiple times
        inline size_t AddMultipleTimes(const Buffer& b, uint32 times)
        {
            return Add(reinterpret_cast<const void*>(b.GetData()), b.GetLength(), times);
        }
        inline size_t AddMultipleTimes(BufferView b, uint32 times)
        {
            return Add(reinterpret_cast<const void*>(b.GetData()), b.GetLength(), times);
        }
        inline size_t AddMultipleTimes(string_view s, uint32 times)
        {
            return Add(reinterpret_cast<const void*>(s.data()), s.size(), times);
        }
        inline size_t AddMultipleTimes(u16string_view s, uint32 times)
        {
            return Add(reinterpret_cast<const void*>(s.data()), s.size() * 2, times);
        }
        // seters
        inline Buffer& operator=(const Buffer& b)
        {
            this->length = 0;
            Add(b.data, b.length, 1);
            return *this;
        }
        inline Buffer& operator=(BufferView b)
        {
            this->length = 0;
            Add(b.GetData(), b.GetLength(), 1);
            return *this;
        }
        inline Buffer& operator=(string_view s)
        {
            this->length = 0;
            Add(s.data(), s.size(), 1);
            return *this;
        }
        inline Buffer& operator=(u16string_view s)
        {
            this->length = 0;
            Add(s.data(), s.size() * 2, 1);
            return *this;
        }
    };

    class EXPORT String
    {
        char* Text{ nullptr };
        uint32 Size{ 0 };
        uint32 Allocated{ 0 };

        bool Grow(uint32 newSize);

      public:
        String() = default;
        String(const std::string_view& text);
        String(const String& s);
        String(String&& s);
        ~String();

        // Static functions
        static uint32 Len(const char* string);
        static bool Add(
              char* destination,
              const char* source,
              uint32 maxDestinationSize,
              uint32 destinationSize          = 0xFFFFFFFF,
              uint32 sourceSize               = 0xFFFFFFFF,
              uint32* resultedDestinationSize = nullptr);
        static bool Set(
              char* destination,
              const char* source,
              uint32 maxDestinationSize,
              uint32 sourceSize               = 0xFFFFFFFF,
              uint32* resultedDestinationSize = nullptr);
        static bool Equals(const char* sir1, const char* sir2, bool ignoreCase = false);
        static bool StartsWith(const char* sir, const char* text, bool ignoreCase = false);
        static bool StartsWith(string_view sir1, string_view sir2, bool ignoreCase = false);
        static bool EndsWith(
              const char* sir,
              const char* text,
              bool ignoreCase    = false,
              uint32 sirTextSize = 0xFFFFFFFF,
              uint32 textSize    = 0xFFFFFFFF);
        static bool Contains(const char* sir, const char* textToFind, bool ignoreCase = false);
        static int32 Compare(const char* sir1, const char* sir2, bool ignoreCase = false);
        // Create string object
        bool Create(uint32 initialAllocatedBuffer = 64);
        bool Create(const char* text);
        bool Create(char* buffer, uint32 bufferSize, bool emptyString = false);

        const char* GetText() const
        {
            return Text;
        }
        uint32 Len() const
        {
            return Size;
        }
        uint32 GetAllocatedSize() const
        {
            return Allocated & 0x7FFFFFFF;
        }

        char GetChar(int32 index) const;
        bool SetChar(int32 index, char value);

        bool Add(const char* text, uint32 size = 0xFFFFFFFF);
        bool Add(string_view text);
        bool Add(const String& text);
        bool Add(const String* text);
        bool AddChar(char ch);
        bool AddChars(char ch, uint32 count);

        bool InsertChar(char character, uint32 position);
        bool DeleteChar(uint32 position);
        bool Delete(uint32 start, uint32 end);

        bool Set(const char* text, uint32 size = 0xFFFFFFFF);
        bool Set(const String& text);
        bool Set(string_view text);
        bool Set(const String* text);
        bool Set(u16string_view unicodeText);
        bool Set(CharacterView unicodeText);
        bool SetChars(char ch, uint32 count);

        bool SetFormat(const char* format, ...);
        bool AddFormat(const char* format, ...);
        string_view Format(const char* format, ...);

        bool Realloc(uint32 newSize);
        void Destroy();
        bool Truncate(uint32 newSize);
        void Clear();

        bool StartsWith(const char* text, bool ignoreCase = false) const;
        bool StartsWith(const String* text, bool ignoreCase = false) const;
        bool StartsWith(const String& text, bool ignoreCase = false) const;
        bool EndsWith(const char* text, bool ignoreCase = false) const;
        bool EndsWith(const String* text, bool ignoreCase = false) const;
        bool EndsWith(const String& text, bool ignoreCase = false) const;
        bool Equals(const char* text, bool ignoreCase = false) const;
        bool Equals(const String& ss, bool ignoreCase = false) const;
        bool Contains(const char* text, bool ignoreCase = false) const;
        bool Contains(const String& ss, bool ignoreCase = false) const;
        int32 CompareWith(const char* text, bool ignoreCase = false) const;

        void ConvertToInternalNewLineFormat();

        inline String& operator=(const String& s)
        {
            this->Set(s);
            return *this;
        }
        inline String& operator=(String&& s)
        {
            if (s.Allocated & 0x80000000)
            {
                // we need to copy
                Set(s.Text, s.Size);
            }
            else
            {
                Text      = s.Text;
                Size      = s.Size;
                Allocated = s.Allocated;

                s.Text      = nullptr;
                s.Size      = 0;
                s.Allocated = 0;
            }
            return *this;
        }
        inline String& operator=(const char* text)
        {
            this->Set(text);
            return *this;
        }

        inline operator char*() const
        {
            return Text;
        }
        inline operator const char*() const
        {
            return Text;
        }
        inline String& operator+=(const String& s)
        {
            this->Add(s);
            return *this;
        }
        inline String& operator+=(const char* text)
        {
            this->Add(text);
            return *this;
        }

        inline bool operator==(const String& s) const
        {
            return this->Equals(s);
        }
        inline bool operator!=(const String& s) const
        {
            return !this->Equals(s);
        }
        inline operator string_view() const
        {
            return string_view{ this->Text, this->Size };
        }
        inline string_view ToStringView() const
        {
            return string_view{ this->Text, this->Size };
        }
        char& operator[](int32 poz);
    };
    class EXPORT UnicodeStringBuilder
    {
        char16* chars;
        uint32 length;
        uint32 allocated;

        void Create(char16* localBuffer, size_t localBufferSize);

      public:
        UnicodeStringBuilder();
        UnicodeStringBuilder(char16* localBuffer, size_t localBufferSize);
        UnicodeStringBuilder(const ConstString& text);
        UnicodeStringBuilder(char16* localBuffer, size_t localBufferSize, const ConstString& text);
        UnicodeStringBuilder(const Graphics::CharacterBuffer& charBuffer);
        UnicodeStringBuilder(char16* localBuffer, size_t localBufferSize, const Graphics::CharacterBuffer& charBuffer);

        UnicodeStringBuilder(const UnicodeStringBuilder& obj);
        UnicodeStringBuilder(UnicodeStringBuilder&& obj) noexcept;

        ~UnicodeStringBuilder();
        void Destroy();

        bool Set(const ConstString& text);
        bool Set(const Graphics::CharacterBuffer& charBuffer);
        bool Add(const ConstString& text);
        bool Add(const Graphics::CharacterBuffer& charBuffer);
        bool AddChar(char16 ch);
        bool Resize(size_t size);

        void ToString(std::string& output) const;
        void ToString(std::u16string& output) const;
        void ToString(std::u8string& output) const;
        void ToPath(std::filesystem::path& output) const;

        inline void Clear()
        {
            length = 0;
        }
        inline void Truncate(uint32 newSize)
        {
            if (newSize < length)
                length = newSize;
        }
        inline uint32 Len() const
        {
            return length;
        }
        inline const char16* GetString() const
        {
            return chars;
        }
        inline u16string_view ToStringView() const
        {
            return u16string_view{ chars, (size_t) length };
        }
        inline operator std::string() const
        {
            std::string temp;
            ToString(temp);
            return temp;
        }
        inline operator std::u8string() const
        {
            std::u8string temp;
            ToString(temp);
            return temp;
        }
        inline operator std::u16string() const
        {
            std::u16string temp;
            ToString(temp);
            return temp;
        }
        inline operator std::filesystem::path() const
        {
            std::filesystem::path temp;
            ToPath(temp);
            return temp;
        }
        inline operator u16string_view() const
        {
            return u16string_view{ chars, (size_t) length };
        }
        inline UnicodeStringBuilder& operator+=(const ConstString& text)
        {
            Add(text);
            return *this;
        }
        inline UnicodeStringBuilder& operator+=(const Graphics::CharacterBuffer& charBuffer)
        {
            Add(charBuffer);
            return *this;
        }
        inline UnicodeStringBuilder& operator=(const ConstString& text)
        {
            Set(text);
            return *this;
        }
        inline UnicodeStringBuilder& operator=(const Graphics::CharacterBuffer& charBuffer)
        {
            Set(charBuffer);
            return *this;
        }

        UnicodeStringBuilder& operator=(const UnicodeStringBuilder& obj);
        UnicodeStringBuilder& operator=(UnicodeStringBuilder&& obj) noexcept;
    };

    enum class NumberParseFlags : uint32
    {
        None       = 0,
        BaseAuto   = 0,
        Base10     = 0x00000001,
        Base8      = 0x00000002,
        Base16     = 0x00000003,
        Base2      = 0x00000004,
        TrimSpaces = 0x00000010,
    };
    namespace Number
    {
        EXPORT optional<uint64> ToUInt64(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);
        EXPORT optional<uint32> ToUInt32(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);
        EXPORT optional<uint16> ToUInt16(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);
        EXPORT optional<uint8> ToUInt8(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);

        EXPORT optional<int64> ToInt64(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);
        EXPORT optional<int32> ToInt32(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);
        EXPORT optional<int16> ToInt16(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);
        EXPORT optional<int8> ToInt8(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);

        EXPORT optional<float> ToFloat(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);
        EXPORT optional<double> ToDouble(
              string_view text, NumberParseFlags flags = NumberParseFlags::None, uint32* size = nullptr);

    }; // namespace Number

    enum class NumericFormatFlags : uint16
    {
        None      = 0,
        LowerCase = 0x0001,
        PlusSign  = 0x0002,
        MinusSign = 0x0004,
        HexPrefix = 0x0008,
        HexSuffix = 0x0010,
        BinPrefix = 0x0020,
        OctPrefix = 0x0040,
    };
    struct NumericFormat
    {
        NumericFormatFlags Flags;
        uint8 Base;
        uint8 GroupSize;
        char GroupSeparator;
        uint8 DigitsCount;
        NumericFormat(NumericFormatFlags flags)
            : Flags(flags), Base(10), GroupSize(0), GroupSeparator(0), DigitsCount(0)
        {
        }
        NumericFormat(NumericFormatFlags flags, uint8 base)
            : Flags(flags), Base(base), GroupSize(0), GroupSeparator(0), DigitsCount(0)
        {
        }
        NumericFormat(NumericFormatFlags flags, uint8 base, uint8 groupSize, char groupSeparator)
            : Flags(flags), Base(base), GroupSize(groupSize), GroupSeparator(groupSeparator), DigitsCount(0)
        {
        }
        NumericFormat(NumericFormatFlags flags, uint8 base, uint8 groupSize, char groupSeparator, uint8 digitsCount)
            : Flags(flags), Base(base), GroupSize(groupSize), GroupSeparator(groupSeparator), DigitsCount(digitsCount)
        {
        }
    };
    class EXPORT NumericFormatter
    {
        char temp[72]; // a minimum of 65 chars must be allocated to support 64 bits for binary translation
        char* heapBuffer;
        string_view ToHexString(uint64 value);
        string_view ToOctString(uint64 value);
        string_view ToBinString(uint64 value);
        string_view ToDecStringUnsigned(uint64 value);
        string_view ToDecStringSigned(int64 value);
        string_view ToBaseUnsigned(uint64 value, uint8 base);
        string_view ToBaseSigned(int64 value, uint8 base);
        string_view ToGenericBase(uint64 value, uint64 base);
        string_view ToStringUnsigned(uint64 value, NumericFormat fmt);
        string_view ToStringSigned(int64 value, NumericFormat fmt);

      public:
        NumericFormatter() : heapBuffer(nullptr)
        {
        }
        ~NumericFormatter()
        {
            if (heapBuffer)
                delete[] heapBuffer;
            heapBuffer = nullptr;
        }
        // ToHex
        inline string_view ToHex(uint64 value)
        {
            return ToHexString(value);
        }
        inline string_view ToHex(uint32 value)
        {
            return ToHexString((uint64) value);
        }
        inline string_view ToHex(uint16 value)
        {
            return ToHexString((uint64) value);
        }
        inline string_view ToHex(uint8 value)
        {
            return ToHexString((uint64) value);
        }
        inline string_view ToHex(int64 value)
        {
            return ToHexString(*(uint64*) &value);
        }
        inline string_view ToHex(int32 value)
        {
            return ToHexString((uint64) (*(uint32*) &value));
        }
        inline string_view ToHex(int16 value)
        {
            return ToHexString((uint64) (*(uint16*) &value));
        }
        inline string_view ToHex(int8 value)
        {
            return ToHexString((uint64) (*(uint8*) &value));
        }

        // ToDec
        inline string_view ToDec(uint64 value)
        {
            return ToDecStringUnsigned(value);
        }
        inline string_view ToDec(uint32 value)
        {
            return ToDecStringUnsigned((uint64) value);
        }
        inline string_view ToDec(uint16 value)
        {
            return ToDecStringUnsigned((uint64) value);
        }
        inline string_view ToDec(uint8 value)
        {
            return ToDecStringUnsigned((uint64) value);
        }
        inline string_view ToDec(int64 value)
        {
            return ToDecStringSigned(value);
        }
        inline string_view ToDec(int32 value)
        {
            return ToDecStringSigned((int64) value);
        }
        inline string_view ToDec(int16 value)
        {
            return ToDecStringSigned((int64) value);
        }
        inline string_view ToDec(int8 value)
        {
            return ToDecStringSigned((int64) value);
        }
        string_view ToDec(float value);
        string_view ToDec(double value);

        // ToOct
        inline string_view ToOct(uint64 value)
        {
            return ToOctString(value);
        }
        inline string_view ToOct(uint32 value)
        {
            return ToOctString((uint64) value);
        }
        inline string_view ToOct(uint16 value)
        {
            return ToOctString((uint64) value);
        }
        inline string_view ToOct(uint8 value)
        {
            return ToOctString((uint64) value);
        }
        inline string_view ToOct(int64 value)
        {
            return ToOctString(*(uint64*) &value);
        }
        inline string_view ToOct(int32 value)
        {
            return ToOctString((uint64) (*(uint32*) &value));
        }
        inline string_view ToOct(int16 value)
        {
            return ToOctString((uint64) (*(uint16*) &value));
        }
        inline string_view ToOct(int8 value)
        {
            return ToOctString((uint64) (*(uint8*) &value));
        }

        // ToBin
        inline string_view ToBin(uint64 value)
        {
            return ToBinString(value);
        }
        inline string_view ToBin(uint32 value)
        {
            return ToBinString((uint64) value);
        }
        inline string_view ToBin(uint16 value)
        {
            return ToBinString((uint64) value);
        }
        inline string_view ToBin(uint8 value)
        {
            return ToBinString((uint64) value);
        }
        inline string_view ToBin(int64 value)
        {
            return ToBinString(*(uint64*) &value);
        }
        inline string_view ToBin(int32 value)
        {
            return ToBinString((uint64) (*(uint32*) &value));
        }
        inline string_view ToBin(int16 value)
        {
            return ToBinString((uint64) (*(uint16*) &value));
        }
        inline string_view ToBin(int8 value)
        {
            return ToBinString((uint64) (*(uint8*) &value));
        }

        // ToBase
        inline string_view ToBase(uint64 value, uint8 base)
        {
            return ToBaseUnsigned(value, base);
        }
        inline string_view ToBase(uint32 value, uint8 base)
        {
            return ToBaseUnsigned((uint64) value, base);
        }
        inline string_view ToBase(uint16 value, uint8 base)
        {
            return ToBaseUnsigned((uint64) value, base);
        }
        inline string_view ToBase(uint8 value, uint8 base)
        {
            return ToBaseUnsigned((uint64) value, base);
        }
        inline string_view ToBase(int64 value, uint8 base)
        {
            return ToBaseSigned(value, base);
        }
        inline string_view ToBase(int32 value, uint8 base)
        {
            return ToBaseSigned((int64) value, base);
        }
        inline string_view ToBase(int16 value, uint8 base)
        {
            return ToBaseSigned((int64) value, base);
        }
        inline string_view ToBase(int8 value, uint8 base)
        {
            return ToBaseSigned((int64) value, base);
        }

        // ToString
        inline string_view ToString(uint64 value, NumericFormat fmt)
        {
            return ToStringUnsigned(value, fmt);
        }
        inline string_view ToString(uint32 value, NumericFormat fmt)
        {
            return ToStringUnsigned((uint64) value, fmt);
        }
        inline string_view ToString(uint16 value, NumericFormat fmt)
        {
            return ToStringUnsigned((uint64) value, fmt);
        }
        inline string_view ToString(uint8 value, NumericFormat fmt)
        {
            return ToStringUnsigned((uint64) value, fmt);
        }
        inline string_view ToString(int64 value, NumericFormat fmt)
        {
            return ToStringSigned(value, fmt);
        }
        inline string_view ToString(int32 value, NumericFormat fmt)
        {
            return ToStringSigned((int64) value, fmt);
        }
        inline string_view ToString(int16 value, NumericFormat fmt)
        {
            return ToStringSigned((int64) value, fmt);
        }
        inline string_view ToString(int8 value, NumericFormat fmt)
        {
            return ToStringSigned((int64) value, fmt);
        }
    };

    enum class StringEncoding : uint32
    {
        Ascii = 0,
        UTF8,
        Unicode16,
        CharacterBuffer,

        // must be the last member
        Count
    };

    static_assert(std::variant_size_v<ConstString> == static_cast<uint32>(StringEncoding::Count));

    struct ConstStringObject
    {
      private:
        template <typename T>
        inline void BuildFromAlternative(const ConstString& obj, StringEncoding encoding)
        {
            Data     = std::get<T>(obj).data();
            Length   = std::get<T>(obj).length();
            Encoding = encoding;
        }

      public:
        const void* Data;
        size_t Length;
        StringEncoding Encoding;
        inline ConstStringObject() : Data(nullptr), Length(0), Encoding(StringEncoding::Ascii)
        {
        }
        inline ConstStringObject(const ConstString& obj)
        {
            switch (obj.index())
            {
            case 0:
                BuildFromAlternative<string_view>(obj, StringEncoding::Ascii);
                break;
            case 1:
                BuildFromAlternative<u8string_view>(obj, StringEncoding::UTF8);
                break;
            case 2:
                BuildFromAlternative<u16string_view>(obj, StringEncoding::Unicode16);
                break;
            case 3:
                BuildFromAlternative<CharacterView>(obj, StringEncoding::CharacterBuffer);
                break;
            default:
                throw std::bad_variant_access();
            }
        }
    };

    template <uint32 size>
    class LocalString : public String
    {
        static_assert(size > 0);
        char tempBuffer[size];

      public:
        LocalString()
        {
            Create(tempBuffer, size, true);
        }
    };
    template <size_t size>
    class LocalUnicodeStringBuilder : public UnicodeStringBuilder
    {
        char16 tempBuffer[size];

      public:
        LocalUnicodeStringBuilder() : UnicodeStringBuilder(tempBuffer, size)
        {
        }
        LocalUnicodeStringBuilder(const Graphics::CharacterBuffer& charBuffer)
            : UnicodeStringBuilder(tempBuffer, size, charBuffer)
        {
        }
        LocalUnicodeStringBuilder(const ConstString& text) : UnicodeStringBuilder(tempBuffer, size, text)
        {
        }
    };
    template <uint16 Size = 0xFFFF, typename T = char, typename T_view = std::string_view>
    class EXPORT GenericFixSizeString
    {
        static constexpr uint16 ACTUAL_SIZE = Size != 0xFFFF ? Size : 61 + (sizeof(T) - 1) * 2;
        static_assert(ACTUAL_SIZE > 0);
        static_assert(
              (std::is_same<T, char>::value && std::is_same<T_view, string_view>::value) ||
              (std::is_same<T, char8>::value && std::is_same<T_view, string_view>::value) ||
              (std::is_same<T, char16>::value && std::is_same<T_view, u16string_view>::value) ||
              (std::is_same<T, char32_t>::value && std::is_same<T_view, std::u32string_view>::value));
        T data[ACTUAL_SIZE + 1];
        uint16 size;

      public:
        GenericFixSizeString() : size(0)
        {
            data[0] = 0;
        }
        GenericFixSizeString(T_view txt)
        {
            Set(txt);
        }
        constexpr inline operator T_view() const
        {
            return T_view{ data, size };
        }
        constexpr inline operator bool() const
        {
            return this->size != 0;
        }
        void Set(T_view txt)
        {
            size = (uint16) std::min((size_t) ACTUAL_SIZE, txt.length());
            memcpy(data, txt.data(), size * sizeof(T));
            data[size] = 0;
        }
        void Set(const T* text)
        {
            if (text)
            {
                const T* e = text;
                while (*e)
                    e++;
                Set(string_view{ text, static_cast<size_t>(e - text) });
            }
            else
            {
                Clear();
            }
        }
        constexpr bool AddChar(T ch)
        {
            if (size < ACTUAL_SIZE)
            {
                data[size++] = ch;
                data[size]   = 0;
                return true;
            }
            return false;
        }
        constexpr bool Truncate(uint16 newSize)
        {
            if (newSize < size)
            {
                size          = newSize;
                data[newSize] = 0;
                return true;
            }
            return false;
        }
        constexpr inline uint16 Len() const
        {
            return size;
        }
        constexpr inline const T* GetText() const
        {
            return data;
        }
        constexpr inline uint16 MaxSize() const
        {
            return ACTUAL_SIZE;
        }
        inline GenericFixSizeString& operator=(T_view txt)
        {
            Set(txt);
            return *this;
        }
        inline void Clear()
        {
            this->data[0] = 0;
            this->size    = 0;
        }
        constexpr inline bool Empty() const
        {
            return this->size == 0;
        }
    };
    template <uint16 Size>
    using FixSizeString = GenericFixSizeString<Size, char, string_view>;

    template <uint16 Size>
    using FixSizeUnicode = GenericFixSizeString<Size, char16_t, u16string_view>;

    class EXPORT KeyUtils
    {
        KeyUtils() = delete;

      public:
        constexpr static const uint32 KEY_SHIFT_MASK = 0x7000;
        constexpr static const uint32 KEY_SHIFT_BITS = 12;
        constexpr static const uint32 KEY_CODE_MASK  = 0xFF;

        /// Returns the name of the Key without modifiers
        static string_view GetKeyName(Input::Key keyCode);
        static string_view GetKeyModifierName(Input::Key keyCode);
        static string_view GetKeyNamePadded(Input::Key keyCode);
        static bool ToString(Input::Key keyCode, char* text, uint32 maxTextSize);
        static bool ToString(Input::Key keyCode, Utils::String& text);
        static Input::Key FromString(string_view stringRepresentation);
        static Input::Key KeyModifiersFromString(string_view stringRepresentation);

        /// Display helpers: map the logical key to the physical key the user presses (see Input::ModifierMap)
        /// and use platform modifier names (e.g. "Opt+" for Alt on macOS). ToString stays canonical (serialization).
        static string_view GetKeyModifierDisplayName(Input::Key keyCode);
        static bool ToDisplayString(Input::Key keyCode, Utils::String& text);
        /// same as ToDisplayString but with an explicit modifier profile (e.g. to preview a profile before applying it)
        static bool ToDisplayString(Input::Key keyCode, const Input::ModifierMap& map, Utils::String& text);

        static Input::Key CreateHotKey(char16 hotKey, Input::Key modifier = Input::Key::None);
    };
} // namespace Utils

namespace Input
{
    /// Bijective remapping of the Ctrl/Alt/Shift modifier combinations, applied to every incoming input event
    /// (physical -> logical) and to every displayed key (logical -> physical). Identity costs one branch per event.
    class EXPORT ModifierMap
    {
        uint8 toLogical[8];
        uint8 toPhysical[8];
        bool identity;

      public:
        ModifierMap();
        static ModifierMap Identity();
        /// ctrlActsAs / altActsAs: the logical modifier(s) produced by the physical Ctrl / Alt key.
        /// Returns nullopt when the result is not a bijection (it would make some shortcuts unreachable).
        static std::optional<ModifierMap> FromAssignments(Key ctrlActsAs, Key altActsAs);

        Key ToLogical(Key physical) const;
        Key ToPhysical(Key logical) const;
        Key GetCtrlActsAs() const;
        Key GetAltActsAs() const;
        inline bool IsIdentity() const
        {
            return identity;
        }
    };

    enum class KeyBindingFlags : uint8
    {
        None                  = 0,
        ShiftExtendsSelection = 1, // also matches the same key + Shift (and reports it as "extend selection")
        ReadOnly              = 2, // listed for discoverability, can not be rebound
        RequiresRestart       = 4, // a new value is used only after the application restarts
    };

    /// A named, rebindable keyboard shortcut. `Key` is the current (effective) key, `DefaultKey` the built-in one.
    struct KeyBinding
    {
        Input::Key Key;
        Input::Key DefaultKey;
        const char* Caption;     // stable identifier (used as the settings name)
        const char* Explanation; // human readable description
        uint32 CommandId;
        KeyBindingFlags Flags;

        constexpr KeyBinding(
              Input::Key key, const char* caption, const char* explanation, uint32 commandId, KeyBindingFlags flags = KeyBindingFlags::None)
            : Key(key), DefaultKey(key), Caption(caption), Explanation(explanation), CommandId(commandId), Flags(flags)
        {
        }
        constexpr bool Matches(Input::Key key) const
        {
            return (Key != Input::Key::None) && (Key == key);
        }
        constexpr bool IsModified() const
        {
            return Key != DefaultKey;
        }
        constexpr bool HasFlag(KeyBindingFlags flag) const
        {
            return (static_cast<uint8>(Flags) & static_cast<uint8>(flag)) != 0;
        }
    };

    /// Small open-addressing table: key -> command id. Built when bindings change, queried once per key press.
    class EXPORT KeyMap
    {
        struct Slot
        {
            uint32 key;
            uint32 commandId;
            uint8 flags;
        };
        Slot* slots;
        uint32 capacity; // power of two, 0 = not allocated
        uint32 count;
        uint32 mask;

        const Slot* Find(uint32 key) const;
        void Rehash(uint32 newCapacity);

      public:
        static constexpr uint32 NO_COMMAND = 0xFFFFFFFF;
        struct Result
        {
            uint32 commandId;
            bool extendSelection;
        };

        KeyMap();
        ~KeyMap();
        KeyMap(const KeyMap&)            = delete;
        KeyMap& operator=(const KeyMap&) = delete;
        void Clear();
        /// Ignores Key::None; when two bindings share a key, the first one wins
        void Add(const KeyBinding& binding);
        template <typename Container>
        void Build(const Container& bindings)
        {
            Clear();
            for (const KeyBinding* b : bindings)
                Add(*b);
        }
        /// exact match first; then (if Shift is pressed) the same key without Shift for ShiftExtendsSelection bindings
        Result Resolve(Key keyCode) const;
    };
} // namespace Input

namespace Utils
{

    class EXPORT ColorUtils
    {
        ColorUtils() = delete;

      public:
        static string_view GetColorName(Graphics::Color color);
        static std::optional<Graphics::Color> GetColor(std::string_view name);
        static std::optional<Graphics::ColorPair> GetColorPair(std::string_view name);
    };

    class EXPORT IniValueArray
    {
        const char* text;
        uint32 len;

      public:
        IniValueArray() : text(nullptr), len(0)
        {
        }
        IniValueArray(string_view obj) : text(obj.data()), len((uint32) obj.size())
        {
        }

        optional<uint64> AsUInt64() const;
        optional<int64> AsInt64() const;
        optional<uint32> AsUInt32() const;
        optional<int32> AsInt32() const;
        optional<bool> AsBool() const;
        optional<Input::Key> AsKey() const;
        inline optional<const char*> AsString() const
        {
            return text;
        }
        inline optional<string_view> AsStringView() const
        {
            return string_view(text, len);
        };
        optional<Graphics::Size> AsSize() const;
        optional<float> AsFloat() const;
        optional<double> AsDouble() const;

        uint64 ToUInt64(uint64 defaultValue = 0) const;
        uint32 ToUInt32(uint32 defaultValue = 0) const;
        int64 ToInt64(int64 defaultValue = -1) const;
        int32 ToInt32(int32 defaultValue = -1) const;
        bool ToBool(bool defaultValue = false) const;
        Input::Key ToKey(Input::Key defaultValue = Input::Key::None) const;
        const char* ToString(const char* defaultValue = nullptr) const;
        string_view ToStringView(string_view defaultValue = string_view{}) const;
        Graphics::Size ToSize(Graphics::Size defaultValue = Graphics::Size()) const;
        float ToFloat(float defaultValue = 0.0f) const;
        double ToDouble(double defaultValue = 0.0) const;

        inline bool HasValue() const
        {
            return text != nullptr;
        }
    };
    class EXPORT IniValue
    {
        void* Data;

      public:
        IniValue() : Data(nullptr)
        {
        }
        IniValue(void* data) : Data(data){};

        optional<uint64> AsUInt64() const;
        optional<int64> AsInt64() const;
        optional<uint32> AsUInt32() const;
        optional<int32> AsInt32() const;
        optional<bool> AsBool() const;
        optional<Input::Key> AsKey() const;
        optional<const char*> AsString() const;
        optional<string_view> AsStringView() const;
        optional<Graphics::Size> AsSize() const;
        optional<float> AsFloat() const;
        optional<double> AsDouble() const;
        optional<Graphics::Color> AsColor() const;
        optional<Graphics::ColorPair> AsColorPair() const;

        uint64 ToUInt64(uint64 defaultValue = 0) const;
        uint32 ToUInt32(uint32 defaultValue = 0) const;
        int64 ToInt64(int64 defaultValue = -1) const;
        int32 ToInt32(int32 defaultValue = -1) const;
        bool ToBool(bool defaultValue = false) const;
        Input::Key ToKey(Input::Key defaultValue = Input::Key::None) const;
        const char* ToString(const char* defaultValue = nullptr) const;
        string_view ToStringView(string_view defaultValue = string_view{}) const;
        Graphics::Size ToSize(Graphics::Size defaultValue = Graphics::Size()) const;
        float ToFloat(float defaultValue = 0.0f) const;
        double ToDouble(double defaultValue = 0.0) const;
        Graphics::Color ToColor(Graphics::Color defaultColor = Graphics::Color::Transparent) const;
        Graphics::ColorPair ToColorPair(Graphics::ColorPair defaultColorPair = Graphics::NoColorPair) const;

        bool IsArray() const;
        uint32 GetArrayCount() const;
        IniValueArray operator[](uint32 index) const;

        string_view GetName() const;

        inline bool HasValue() const
        {
            return Data != nullptr;
        }

        void operator=(bool value);
        void operator=(uint32 value);
        void operator=(uint64 value);
        void operator=(int32 value);
        void operator=(int64 value);
        void operator=(float value);
        void operator=(double value);
        void operator=(const char* value);
        void operator=(string_view value);
        void operator=(Graphics::Size value);
        void operator=(Input::Key value);
        void operator=(Graphics::Color value);
        void operator=(Graphics::ColorPair value);
        void operator=(const initializer_list<const char*>& values);
        void operator=(const initializer_list<std::string>& values);
        void operator=(const initializer_list<bool>& values);
        void operator=(const initializer_list<uint32>& values);
        void operator=(const initializer_list<uint64>& values);
        void operator=(const initializer_list<int32>& values);
        void operator=(const initializer_list<int64>& values);
        void operator=(const initializer_list<float>& values);
        void operator=(const initializer_list<double>& values);
    };
    class EXPORT IniSection
    {
        void* Data;

      public:
        class EXPORT Iterator
        {
            alignas(void*) uint8 data[32];
            Iterator(void*);

          public:
            friend class IniSection;
            ~Iterator();
            Iterator& operator++();
            bool operator!=(const Iterator& it);
            IniValue operator*();
        };

      public:
        IniSection() : Data(nullptr)
        {
        }
        IniSection(void* data) : Data(data){};

        inline bool Exists() const
        {
            return Data != nullptr;
        }
        string_view GetName() const;
        IniValue GetValue(string_view keyName);
        vector<IniValue> GetValues() const;
        IniValue operator[](string_view keyName);

        Iterator begin();
        Iterator end();

        void Clear();
        bool DeleteValue(string_view keyName);
        bool HasValue(string_view keyName);

        void UpdateValue(string_view name, bool value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, uint32 value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, uint64 value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, int32 value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, int64 value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, float value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, double value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const char* value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, string_view value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, Graphics::Size value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, Input::Key value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, Graphics::Color value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, Graphics::ColorPair value, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const initializer_list<std::string>& values, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const initializer_list<const char*>& values, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const initializer_list<bool>& values, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const initializer_list<int32>& values, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const initializer_list<int64>& values, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const initializer_list<uint32>& values, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const initializer_list<uint64>& values, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const initializer_list<float>& values, bool dontUpdateIfValueExits);
        void UpdateValue(string_view name, const initializer_list<double>& values, bool dontUpdateIfValueExits);
    };
    class EXPORT IniObject
    {
        void* Data;
        bool Init();

      public:
        class EXPORT Iterator
        {
            alignas(void*) uint8 data[32];
            Iterator(void*);

          public:
            friend class IniObject;
            ~Iterator();
            Iterator& operator++();
            bool operator!=(const Iterator& it);
            IniSection operator*();
        };

      public:
        IniObject();
        ~IniObject();

        bool CreateFromString(string_view text);
        bool CreateFromFile(const std::filesystem::path& fileName);
        bool Save(const std::filesystem::path& fileName);
        bool Create();
        void Clear();

        bool HasSection(string_view name) const;
        IniSection GetSection(string_view name);
        IniSection CreateSection(string_view name, bool emptyContent);
        inline IniSection operator[](string_view name)
        {
            return CreateSection(name, false);
        }
        IniValue GetValue(string_view valuePath);
        vector<IniSection> GetSections() const;
        uint32 GetSectionsCount();

        Iterator begin();
        Iterator end();

        bool DeleteSection(string_view name);
        bool DeleteValue(string_view valuePath);

        string_view ToString(bool sorted = true);
    };

}; // namespace Utils
namespace OS
{
    class EXPORT Clipboard
    {
        Clipboard() = delete;

      public:
        static bool SetText(const ConstString& text);
        static bool GetText(Utils::UnicodeStringBuilder& text);
        static bool Clear();
        static bool HasText();
    };
    class EXPORT DataObject
    {
      protected:
        // virtual methods (protected)
        virtual bool ReadBuffer(void* buffer, uint32 bufferSize, uint32& bytesRead);
        virtual bool WriteBuffer(const void* buffer, uint32 bufferSize, uint32& bytesWritten);

      public:
        virtual ~DataObject();

        // virtual methods (public)
        virtual uint64 GetSize();
        virtual uint64 GetCurrentPos();
        virtual bool SetSize(uint64 newSize);
        virtual bool SetCurrentPos(uint64 newPosition);
        virtual void Close();

        // read methods
        bool Read(void* buffer, uint32 bufferSize, uint32& bytesRead);
        bool Read(void* buffer, uint32 bufferSize);
        bool Read(uint64 offset, void* buffer, uint32 bufferSize, uint32& bytesRead);
        bool Read(Utils::Buffer& buf, uint32 size);
        bool Read(uint64 offset, Utils::Buffer& buf, uint32 size);

        template <typename T>
        bool Read(T& obj)
        {
            return Read((void*) &obj, (uint32) sizeof(T));
        }

        // write methods
        bool Write(const void* buffer, uint32 bufferSize, uint32& bytesWritten);
        bool Write(const void* buffer, uint32 bufferSize);
        bool Write(uint64 offset, const void* buffer, uint32 bufferSize, uint32& bytesWritten);
        bool Write(string_view text);
        bool Write(uint64 offset, string_view text, uint32& bytesWritten);
        template <typename T>
        bool Write(const T& obj)
        {
            return Write((const void*) &obj, (uint32) sizeof(T));
        }
        template <typename T>
        bool Write(uint64 offset, const T& obj)
        {
            uint32 bytesWritten;
            return (Write(offset, (const void*) &obj, (uint32) sizeof(T), bytesWritten)) && (bytesWritten == sizeof(T));
        }
    };

    class EXPORT File : public DataObject
    {
        union
        {
            void* Handle;
            uint64 u64Value;
            uint32 u32Value;
            int fid;
        } FileID;

      protected:
        bool ReadBuffer(void* buffer, uint32 bufferSize, uint32& bytesRead) override;
        bool WriteBuffer(const void* buffer, uint32 bufferSize, uint32& bytesWritten) override;

      public:
        File();
        ~File();

        /**
         * Opens a file for Read/Write. The file MUST exists. The file pointer will be set at the end of the file.
         * @param[in] filePath is the full path to an existing file.
         */
        bool OpenWrite(const std::filesystem::path& filePath);
        /**
         * Opens a file for Read. The file MUST exists. The file pointer will be set at the begining of the file.
         * @param[in] filePath is the full path to an existing file.
         */
        bool OpenRead(const std::filesystem::path& filePath);
        /**
         * Creates a new file. If the file exists and overwriteExisting parameter is set to true, it will be
         * overwritten.
         * @param[in] filePath is the full path to an existing file.
         * @param[in] overwriteExisting - if set to true and the file exists it will overwrite the file. If set to false
         * and a file exists, will fail to overwrite and the method will return false.
         */
        bool Create(const std::filesystem::path& filePath, bool overwriteExisting = true);

        uint64 GetSize() override;
        uint64 GetCurrentPos() override;
        bool SetSize(uint64 newSize) override;
        bool SetCurrentPos(uint64 newPosition) override;
        void Close() override;

        static Utils::Buffer ReadContent(const std::filesystem::path& path);
        static bool WriteContent(const std::filesystem::path& path, Utils::BufferView buf);
        static bool WriteContent(const std::filesystem::path& path, string_view text);
    };

    class EXPORT MemoryFile : public DataObject
    {
        uint8* buffer;
        uint64 size;
        uint64 allocated;
        uint64 pos;

      protected:
        bool ReadBuffer(void* buffer, uint32 bufferSize, uint32& bytesRead) override;
        bool WriteBuffer(const void* buffer, uint32 bufferSize, uint32& bytesWritten) override;

      public:
        MemoryFile();
        ~MemoryFile();

        bool Create(uint64 allocatedMemory = 0);
        bool Create(const void* buffer, uint64 size);

        uint64 GetSize() override;
        uint64 GetCurrentPos() override;
        bool SetSize(uint64 newSize) override;
        bool SetCurrentPos(uint64 newPosition) override;
        void Close() override;
    };

    class EXPORT DateTime
    {
        uint32 year, month, day, hour, minute, second;
        char strFormat[32];

      public:
        DateTime();
        void Reset();
        bool CreateFrom(const std::filesystem::directory_entry& entry);
        bool CreateFromFileTime(const uint32 low, const uint32 high);
        bool CreateFromFileTime(const uint64 entry);
        bool CreateFromFATUTC(const uint32 entry);
        bool CreateFromTimestamp(const uint64 timestamp);
        std::string_view GetStringRepresentation();
        inline uint32 GetYear() const
        {
            return year;
        }
        inline uint32 GetMonth() const
        {
            return month;
        }
        inline uint32 GetDay() const
        {
            return day;
        }
        inline uint32 GetHour() const
        {
            return hour;
        }
        inline uint32 GetMinute() const
        {
            return minute;
        }
        inline uint32 GetSecond() const
        {
            return second;
        }
    };

    class EXPORT Library
    {
        void* libraryHandle;

      public:
        Library();
        bool Load(const std::filesystem::path& path);
        void* GetFunction(const char* functionName) const;
        template <typename T>
        inline T GetFunction(const char* functionName) const
        {
            return reinterpret_cast<T>(GetFunction(functionName));
        }
    };

    enum class SpecialFolder : uint32
    {
        AppPath = 0,
        Desktop,
        Documents,
        LocalDocuments,
        Downloads,
        LocalDownloads,
        Music,
        LocalMusic,
        Pictures,
        LocalPictures,
        Videos,
        LocalVideos,
    };

    struct FSLocationData
    {
        std::string locationName;
        std::filesystem::path locationPath;
    };

    using SpecialFolderMap = std::map<SpecialFolder, FSLocationData>;
    using RootsVector      = vector<FSLocationData>;

    /// Fills the specialFolders map and roots vector with paths
    EXPORT void GetSpecialFolders(SpecialFolderMap& specialFolders, RootsVector& roots);
    EXPORT std::filesystem::path GetCurrentApplicationPath();

    /// Returns true when the application runs in a sandbox whose file system is separate from the user's machine
    /// (the Browser frontend). In that case the file dialogs show Upload / Download buttons and files can be sent to
    /// the user with DownloadFile.
    EXPORT bool IsHostFileTransferAvailable();
    /// Sends a copy of `file` to the user's machine (the Browser frontend starts a download). Returns false when the
    /// frontend does not support it (see IsHostFileTransferAvailable) or the file cannot be read.
    EXPORT bool DownloadFile(const std::filesystem::path& file);

} // namespace OS
namespace Graphics
{
    enum class Alignament : uint8
    {
        TopLeft = 0,
        Top,
        TopRight,
        Right,
        BottomRight,
        Bottom,
        BottomLeft,
        Left,
        Center
    };
    enum class SpecialChars : uint32
    {
        BoxTopLeftCornerDoubleLine = 0,
        BoxTopRightCornerDoubleLine,
        BoxBottomRightCornerDoubleLine,
        BoxBottomLeftCornerDoubleLine,
        BoxHorizontalDoubleLine,
        BoxVerticalDoubleLine,
        BoxCrossDoubleLine,

        BoxTopLeftCornerSingleLine,
        BoxTopRightCornerSingleLine,
        BoxBottomRightCornerSingleLine,
        BoxBottomLeftCornerSingleLine,
        BoxHorizontalSingleLine,
        BoxVerticalSingleLine,
        BoxCrossSingleLine,

        // arrows
        ArrowUp,
        ArrowDown,
        ArrowLeft,
        ArrowRight,
        ArrowUpDown,
        ArrowLeftRight,

        // Blocks
        Block0,
        Block25,
        Block50,
        Block75,
        Block100,
        BlockUpperHalf,
        BlockLowerHalf,
        BlockLeftHalf,
        BlockRightHalf,
        BlockCentered,

        // Trangles
        TriangleUp,
        TriangleDown,
        TriangleLeft,
        TriangleRight,

        // symbols
        CircleFilled,
        CircleEmpty,
        CheckMark,
        MenuSign,
        FourPoints,
        ThreePointsHorizontal,

        // extended ascii codes (195 / 251C, 194 / 252C, 180 / 2524, 193 / 2534) / Graphics Extended Code Page 1252
        // https://en.wikipedia.org/wiki/Windows-1252
        BoxMidleLeft,
        BoxMidleTop,
        BoxMidleRight,
        BoxMidleBottom,

        // always last
        Count
    };

    enum class TextAlignament : uint32
    {
        Left   = 0x00,
        Center = 0x01,
        Right  = 0x02,
    };

    namespace ProgressStatus
    {
        enum class Flags : uint32
        {
            None                     = 0,
            DisableDelayedActivation = 0x0001,
            AlwaysUpdate             = 0x0002
        };
        void EXPORT Init(const ConstString& Title, uint64 maxValue = 0, Flags flags = Flags::None);
        bool EXPORT Update(uint64 value, const ConstString& content);
        bool EXPORT Update(uint64 value);
    }; // namespace ProgressStatus

    enum class WriteTextFlags : uint32
    {
        None            = 0,
        SingleLine      = 0x0000001,
        MultipleLines   = 0x0000002,
        OverwriteColors = 0x0000004,
        HighlightHotKey = 0x0000008,
        ClipToWidth     = 0x0000010,
        FitTextToWidth  = 0x0000020,
        WrapToWidth     = 0x0000040,
        LeftMargin      = 0x0000080,
        RightMargin     = 0x0000100,
    };
    struct WriteTextParams
    {
        WriteTextFlags Flags;
        ColorPair Color;
        ColorPair HotKeyColor;
        TextAlignament Align;
        uint32 HotKeyPosition;
        int X, Y;
        uint32 Width;

        WriteTextParams() : Flags(WriteTextFlags::None), Align(TextAlignament::Left)
        {
        }
        WriteTextParams(WriteTextFlags flags) : Flags(flags), Align(TextAlignament::Left)
        {
        }
        WriteTextParams(WriteTextFlags flags, TextAlignament align) : Flags(flags), Align(align)
        {
        }
    };

    class EXPORT Rect
    {
        int X, Y, Width, Height;

      public:
        Rect() : X(0), Y(0), Width(0), Height(0)
        {
        }
        Rect(Point p, Size s) : X(p.X), Y(p.Y), Width(s.Width), Height(s.Height)
        {
        }
        bool Create(int x, int y, int width, int height, Alignament align);
        void Create(int left, int top, int right, int bottom);
        inline bool Contains(int x, int y) const
        {
            return (x >= this->X) && (y >= this->Y) && (x < (this->X + this->Width)) && (y < (this->Y + this->Height));
        }
        inline int GetCenterX() const
        {
            return X + (Width >> 1);
        }
        inline int GetCenterY() const
        {
            return Y + (Height >> 1);
        }
        inline int GetX() const
        {
            return X;
        }
        inline int GetY() const
        {
            return Y;
        }
        inline uint32 GetWidth() const
        {
            return (uint32) Width;
        }
        inline uint32 GetHeight() const
        {
            return (uint32) Height;
        }
        inline int GetLeft() const
        {
            return X;
        }
        inline int GetTop() const
        {
            return Y;
        }
        inline int GetRight() const
        {
            return X + Width - 1;
        }
        inline int GetBottom() const
        {
            return Y + Height - 1;
        }
    };

    class EXPORT Clip
    {
      public:
        struct
        {
            int X, Y, Width, Height;
        } ClipRect;
        struct
        {
            int X, Y;
        } ScreenPosition;
        bool Visible;

      public:
        Clip();
        Clip(const Clip& parent, int relative_x, int relative_y, int width, int height);
        Clip(int x, int y, int width, int height);
        void Reset();
        void Set(const Clip& parent, int relativeLeft, int relativeTop, int relativeRight, int relativeBottom);
        void Set(int x, int y, int width, int height);
    };

    class EXPORT CharacterBuffer
    {
        Character* Buffer;
        uint32 Count;
        uint32 Allocated;

        bool Grow(size_t newSize);

      public:
        static constexpr uint32 INVALID_HOTKEY_OFFSET = 0xFFFFFFFF;

        void Swap(CharacterBuffer&) noexcept;
        CharacterBuffer();
        inline CharacterBuffer(const CharacterBuffer& obj)
        {
            Buffer = nullptr;
            Count = Allocated = 0;
            Set(obj);
        }
        inline CharacterBuffer(CharacterBuffer&& obj) noexcept
        {
            Buffer = nullptr;
            Count = Allocated = 0;
            Swap(obj);
        }
        ~CharacterBuffer();

        void Destroy();
        void Clear();

        inline uint32 Len() const
        {
            return Count;
        }
        inline uint32 GetAllocatedChars() const
        {
            return Allocated;
        }
        inline Character* GetBuffer() const
        {
            return Buffer;
        }
        inline bool IsValid() const
        {
            return Buffer != nullptr;
        }
        inline bool IsEmpty() const
        {
            return (Buffer == nullptr) || (Count == 0);
        }

        bool Resize(uint32 size, char16 character = ' ', ColorPair color = NoColorPair);
        bool Fill(char16 character, uint32 size, ColorPair color = NoColorPair);
        bool Set(const CharacterBuffer& obj);
        bool Add(const ConstString& text, ColorPair color = NoColorPair);
        bool Set(const ConstString& text, ColorPair color = NoColorPair);
        bool SetWithHotKey(
              const ConstString& text,
              uint32& hotKeyCharacterPosition,
              Input::Key& hotKey,
              Input::Key hotKeyModifier = Input::Key::None,
              ColorPair color           = NoColorPair);

        bool Delete(uint32 start, uint32 end);
        bool DeleteChar(uint32 position);
        bool Insert(const ConstString& text, uint32 position, ColorPair color = NoColorPair);
        bool InsertChar(uint16 characterCode, uint32 position, ColorPair color = NoColorPair);
        bool SetColor(uint32 start, uint32 end, ColorPair color);
        void SetColor(ColorPair color);
        bool CopyString(Utils::String& text, uint32 start, uint32 end);
        bool CopyString(Utils::String& text);
        bool ConvertToUpper(uint32 start, uint32 end);
        bool ConvertToLower(uint32 start, uint32 end);

        int32 Find(const ConstString& text, bool ignoreCase = true) const;
        inline bool Contains(const ConstString& text, bool ignoreCase = true) const
        {
            return Find(text, ignoreCase) != -1;
        }
        int32 CompareWith(const CharacterBuffer& obj, bool ignoreCase = true) const;
        optional<uint32> FindNext(uint32 startOffset, bool (*shouldSkip)(uint32 offset, Character ch)) const;
        optional<uint32> FindPrevious(uint32 startOffset, bool (*shouldSkip)(uint32 offset, Character ch)) const;

        bool ToString(std::string& output) const;
        bool ToString(std::u16string& output) const;
        bool ToPath(std::filesystem::path& output) const;

        inline CharacterBuffer& operator=(const CharacterBuffer& obj)
        {
            Set(obj);
            return *this;
        }
        inline CharacterBuffer& operator=(CharacterBuffer&& obj) noexcept
        {
            Swap(obj);
            return *this;
        }
        inline operator std::string() const
        {
            std::string temp;
            ToString(temp);
            return temp;
        }
        inline operator std::u16string() const
        {
            std::u16string temp;
            ToString(temp);
            return temp;
        }
        inline operator std::filesystem::path() const
        {
            std::filesystem::path temp;
            ToPath(temp);
            return temp;
        }
        inline operator Utils::CharacterView() const
        {
            return Utils::CharacterView(Buffer, Count);
        }
        inline Utils::CharacterView SubString(size_t start, size_t end) const
        {
            if ((end > start) && (Buffer) && (end <= Count))
                return Utils::CharacterView{ Buffer + start, end - start };
            return Utils::CharacterView{ nullptr, 0 };
        }
    };

    enum class ImageRenderingMethod : uint32
    {
        PixelTo16ColorsSmallBlock,
        PixelTo64ColorsLargeBlock,
        GrayScale,
        AsciiArt
    };
    enum class ImageScaleMethod : uint32
    {
        NoScale = 1,
        Scale50 = 2,
        Scale33 = 3,
        Scale25 = 4,
        Scale20 = 5,
        Scale10 = 10,
        Scale5  = 20
    };
    struct EXPORT Pixel
    {
        union
        {
            uint32 ColorValue;
            struct
            {
                uint8 Blue, Green, Red, Alpha;
            };
        };
        Pixel() : ColorValue(0)
        {
        }
        Pixel(uint8 red, uint8 green, uint8 blue) : Blue(blue), Green(green), Red(red), Alpha(255)
        {
        }
        explicit Pixel(uint32 value) : ColorValue(value)
        {
        }
        inline uint32 ToGrayScale() const
        {
            return (((((uint32) Red) + ((uint32) Blue) + ((uint32) Green))) * 100U) / (255U * 3);
        }
    };
    class EXPORT Image
    {
        Pixel* pixels;
        uint32 width;
        uint32 height;

      public:
        Image();
        Image(const Image& img);
        Image(Image&& img) noexcept
        {
            this->width  = img.width;
            this->height = img.height;
            this->pixels = img.pixels;
            img.pixels   = nullptr;
            img.width    = 0;
            img.height   = 0;
        }
        ~Image();
        bool Load(const std::filesystem::path& imageFilePath);
        bool Create(uint32 width, uint32 height);
        bool Create(uint32 width, uint32 height, string_view image);
        bool Create(const uint8* imageBuffer, uint32 size);
        inline bool Create(Utils::BufferView buf)
        {
            if (buf.GetLength() <= 0xFFFFFFFF)
                return Create(buf.GetData(), (uint32) buf.GetLength());
            else
                return false;
        }
        bool CreateFromDIB(const uint8* imageBuffer, uint32 size, bool isIcon);
        inline bool CreateFromDIB(Utils::BufferView buf, bool isIcon)
        {
            if (buf.GetLength() <= 0xFFFFFFFF)
                return CreateFromDIB(buf.GetData(), (uint32) buf.GetLength(), isIcon);
            else
                return false;
        }
        bool SetPixel(uint32 x, uint32 y, const Color color);
        bool SetPixel(uint32 x, uint32 y, Pixel colorRGB);

        Pixel GetPixel(uint32 x, uint32 y, Pixel invalidIndexValue = {}) const;
        bool GetPixel(uint32 x, uint32 y, Pixel& color) const;
        Pixel ComputeSquareAverageColor(uint32 x, uint32 y, uint32 sz) const;
        bool Clear(Pixel color);
        bool Clear(const Color color);
        inline uint32 GetWidth() const
        {
            return width;
        }
        inline uint32 GetHeight() const
        {
            return height;
        }
        inline Pixel* GetPixelsBuffer() const
        {
            return pixels;
        }
        Image& operator=(const Image& img);
        Image& operator=(Image&& img) noexcept
        {
            std::swap(this->pixels, img.pixels);
            std::swap(this->width, img.width);
            std::swap(this->height, img.height);
            return *this;
        }
    };
    enum class LineType : uint8
    {
        Single = 0,
        Double,
        SingleThick,
        Border,
        Ascii,
        AsciiRound,
        SingleRound,
    };

    class EXPORT Canvas;
    class EXPORT Renderer
    {
      protected:
        Character* Characters;
        Character** OffsetRows;
        uint32 Width, Height;
        int TranslateX, TranslateY;
        struct
        {
            int Left, Top, Right, Bottom;
            bool Visible;
        } Clip, ClipCopy;
        bool ClipHasBeenCopied;
        struct
        {
            uint32 X, Y;
            bool Visible;
        } Cursor;

        Renderer();
        ~Renderer();

        void _Destroy();
        bool _ClearEntireSurface(int character, ColorPair color);
        bool _Compute_DrawTextInfo_SingleLine_(
              const WriteTextParams& params, size_t charactersCount, void* drawTextInfoOutput);

      public:
        // Horizontal lines
        bool FillHorizontalLine(int left, int y, int right, int charCode, ColorPair color);
        bool FillHorizontalLineSize(int x, int y, uint32 size, int charCode, ColorPair color);
        bool FillHorizontalLineWithSpecialChar(int left, int y, int right, SpecialChars charID, ColorPair color);
        bool DrawHorizontalLine(int left, int y, int right, ColorPair color, bool singleLine = true);

        // Vertical lines
        bool FillVerticalLine(int x, int top, int bottom, int charCode, ColorPair color);
        bool FillVerticalLineSize(int x, int y, uint32 size, int charCode, ColorPair color);
        bool FillVerticalLineWithSpecialChar(int x, int top, int bottom, SpecialChars charID, ColorPair color);
        bool DrawVerticalLine(int x, int top, int bottom, ColorPair color, bool singleLine = true);

        // Rectangle
        bool FillRect(int left, int top, int right, int bottom, int charCode, ColorPair color);
        bool FillRectSize(int x, int y, uint32 width, uint32 height, int charCode, ColorPair color);
        bool DrawRect(int left, int top, int right, int bottom, ColorPair color, LineType lineType);
        bool DrawRectSize(int x, int y, uint32 width, uint32 height, ColorPair color, LineType lineType);

        // Characters
        bool GetCharacter(int x, int y, Character& c);
        bool WriteCharacter(int x, int y, int charCode, ColorPair color);
        bool WriteSpecialCharacter(int x, int y, SpecialChars charID, ColorPair color);

        // Texts
        bool WriteText(const ConstString& text, const WriteTextParams& params);

        // Single line wrappers
        bool WriteSingleLineCharacterBuffer(int x, int y, Utils::CharacterView charView, bool noTransparency = true);
        bool WriteSingleLineText(int x, int y, const ConstString& text, ColorPair color);
        bool WriteSingleLineText(int x, int y, const ConstString& text, ColorPair color, TextAlignament align);
        bool WriteSingleLineText(
              int x, int y, const ConstString& text, ColorPair color, ColorPair hotKeyColor, uint32 hotKeyOffset);
        bool WriteSingleLineText(
              int x,
              int y,
              const ConstString& text,
              ColorPair color,
              ColorPair hotKeyColor,
              uint32 hotKeyOffset,
              TextAlignament align);
        bool WriteSingleLineText(int x, int y, uint32 width, const ConstString& text, ColorPair color);
        bool WriteSingleLineText(
              int x, int y, uint32 width, const ConstString& text, ColorPair color, TextAlignament align);
        bool WriteSingleLineText(
              int x,
              int y,
              uint32 width,
              const ConstString& text,
              ColorPair color,
              ColorPair hotKeyColor,
              uint32 hotKeyOffset);
        bool WriteSingleLineText(
              int x,
              int y,
              uint32 width,
              const ConstString& text,
              ColorPair color,
              ColorPair hotKeyColor,
              uint32 hotKeyOffset,
              TextAlignament align);

        // Canvas & Images
        bool DrawCanvas(int x, int y, const Canvas& canvas, const ColorPair overwriteColor = NoColorPair);

        // Clear
        bool ClearWithSpecialChar(SpecialChars charID, ColorPair color);
        bool Clear(int charCode, ColorPair color);
        inline bool Clear(int charCode)
        {
            return Clear(charCode, NoColorPair);
        }
        inline bool Clear()
        {
            return Clear(' ', NoColorPair);
        }

        // Clipping
        bool SetClipMargins(int leftMargin, int topMargin, int rightMargin, int bottomMargin);
        bool SetClipRect(const Rect& r);
        bool ResetClip();

        // Cursor
        void HideCursor();
        bool SetCursor(int x, int y);

        // Images
        bool DrawImage(
              const Image& img,
              int x,
              int y,
              ImageRenderingMethod method = ImageRenderingMethod::PixelTo16ColorsSmallBlock,
              ImageScaleMethod scale      = ImageScaleMethod::NoScale);
        Size ComputeRenderingSize(
              const Image& img,
              ImageRenderingMethod method = ImageRenderingMethod::PixelTo16ColorsSmallBlock,
              ImageScaleMethod scale      = ImageScaleMethod::NoScale);
    };

    class EXPORT Canvas : public Renderer
    {
      public:
        Canvas();
        ~Canvas();
        bool Create(uint32 width, uint32 height, int fillCharacter = ' ', ColorPair color = DefaultColorPair);
        bool Resize(uint32 width, uint32 height, int fillCharacter = ' ', ColorPair color = DefaultColorPair);

        // Clipping & Translate
        void SetAbsoluteClip(const Graphics::Clip& clip);
        void ExtendAbsoluteClipInAllDirections(int size);
        void ExtendAbsoluteClipToRightBottomCorner();
        void ClearClip();
        void SetTranslate(int offX, int offY);

        void Reset();
        void DarkenScreen();
        bool ClearEntireSurface(int character, ColorPair color);

        // inlines
        inline uint32 GetWidth() const
        {
            return this->Width;
        }
        inline uint32 GetHeight() const
        {
            return this->Height;
        }
        inline bool GetCursorVisibility() const
        {
            return this->Cursor.Visible;
        }
        inline uint32 GetCursorX() const
        {
            return this->Cursor.X;
        }
        inline uint32 GetCursorY() const
        {
            return this->Cursor.Y;
        }
        inline Character* GetCharactersBuffer() const
        {
            return this->Characters;
        }
    };

}; // namespace Graphics
namespace Controls
{
    namespace Factory
    {
        class EXPORT Label;
        class EXPORT Button;
        class EXPORT Password;
        class EXPORT CheckBox;
        class EXPORT RadioBox;
        class EXPORT Splitter;
        class EXPORT Panel;
        class EXPORT TextField;
        class EXPORT TextArea;
        class EXPORT TabPage;
        class EXPORT Tab;
        class EXPORT CanvasViewer;
        class EXPORT ImageView;
        class EXPORT ListView;
        class EXPORT ComboBox;
        class EXPORT NumericSelector;
        class EXPORT Window;
        class EXPORT Desktop;
        class EXPORT TreeView;
        class EXPORT Grid;
        class EXPORT PropertyList;
        class EXPORT KeySelector;
        class EXPORT ColorPicker;
        class EXPORT CharacterTable;
    }; // namespace Factory

    enum class Event : uint32
    {
        WindowClose,
        WindowAccept,
        ButtonClicked,
        CheckedStatusChanged,
        TextChanged,
        TextFieldValidate,
        PasswordValidate,
        TabChanged,
        ListViewCurrentItemChanged,
        ListViewSelectionChanged,
        ListViewItemChecked,
        ListViewItemPressed,
        ComboBoxSelectedItemChanged,
        ComboBoxClosed,
        ColorPickerSelectedColorChanged,
        ColorPickerClosed,
        TerminateApplication,
        Command,
        NumericSelectorValueChanged,
        SplitterPositionChanged,
        PropertyItemChanged,
        SplitterPanelAutoExpanded,
        SplitterPanelAutoCollapsed,
        KeySelectorChanged,
        Custom,
    };

    using ItemHandle                       = uint32;
    constexpr ItemHandle InvalidItemHandle = 0xFFFFFFFF;
    class EXPORT Control;
    class EXPORT Button;
    class EXPORT TextField;
    class EXPORT ListViewItem;
    class EXPORT ComboBox;
    class EXPORT ListView;
    class EXPORT TreeViewItem;
    class EXPORT TreeView;
    class EXPORT Menu;
    class EXPORT Window;
    class EXPORT Grid;
    class EXPORT PropertyList;

    using namespace Utils;

    class EXPORT ListViewItem
    {
      private:
        GenericRef GetItemDataAsPointer() const;
        bool SetItemDataAsPointer(GenericRef obj);

        void* context;
        ItemHandle item;

        ListViewItem(void* _context, ItemHandle _item) : context(_context), item(_item)
        {
        }

      public:
        enum class Type : uint16
        {
            Normal             = 0,
            Highlighted        = 1,
            GrayedOut          = 2,
            ErrorInformation   = 3,
            WarningInformation = 4,
            Emphasized_1       = 5,
            Emphasized_2       = 6,
            Emphasized_3       = 7,
            Category           = 8,
            Colored            = 9,
            SubItemColored     = 10
        };

      public:
        ListViewItem() : context(nullptr), item(0)
        {
        }

        inline bool IsValid() const
        {
            return context != nullptr;
        }

        bool SetData(uint64 value);
        uint64 GetData(uint64 errorValue) const;
        bool SetCheck(bool value);
        bool IsChecked() const;
        bool SetType(ListViewItem::Type type);
        bool SetText(uint32 subItemIndex, const ConstString& text);
        bool HighlightText(uint32 subItemIndex, uint32 offset, uint32 charactersCount);
        bool SetValues(std::initializer_list<ConstString> value);
        const Graphics::CharacterBuffer& GetText(uint32 subItemIndex) const;
        bool SetXOffset(uint32 value);
        uint32 GetXOffset() const;
        bool SetColor(Graphics::ColorPair color);
        bool SetColor(uint32 subItemIndex, Graphics::ColorPair color);
        bool SetSelected(bool select);
        bool IsSelected() const;
        bool IsCurrent() const;
        bool SetHeight(uint32 Height);
        uint32 GetHeight() const;

        template <typename T>
        constexpr inline bool SetData(Reference<T> obj)
        {
            return this->SetItemDataAsPointer(obj.ToGenericRef());
        }
        template <typename T>
        constexpr inline Reference<T> GetData() const
        {
            return this->GetItemDataAsPointer().ToReference<T>();
        }

        friend class ListView;
    };

    namespace Handlers
    {
        using namespace Graphics;
        using namespace AppCUI;
        using namespace Input;

        using OnButtonPressedHandler = void (*)(Reference<Controls::Button> r);
        using PaintControlHandler    = void (*)(Reference<Controls::Control> control, Renderer& renderer);
        using OnEventHandler        = bool (*)(Reference<Controls::Control> control, Controls::Event eventType, int ID);
        using OnKeyEventHandler     = bool (*)(Reference<Controls::Control> control, Key keyCode, char16 unicodeChar);
        using OnCheckHandler        = void (*)(Reference<Controls::Control> control, bool value);
        using OnFocusHandler        = void (*)(Reference<Controls::Control> control);
        using OnLoseFocusHandler    = void (*)(Reference<Controls::Control> control);
        using OnStartHandler        = void (*)(Reference<Controls::Control> control);
        using OnAfterSetTextHandler = void (*)(Reference<Controls::Control> control);
        using OnTextRightClickHandler    = void (*)(Reference<Controls::Control> control, int x, int y);
        using OnTextColorHandler         = void (*)(Reference<Controls::Control> control, Character* chars, uint32 len);
        using OnValidateCharacterHandler = bool (*)(Reference<Controls::Control> control, char16 character);
        // ListView
        using ListViewItemCompareHandler = int (*)(
              Reference<Controls::ListView> control,
              const Controls::ListViewItem& item1,
              const Controls::ListViewItem& item2);
        using OnListViewItemSelectedHandler = void (*)(Reference<Controls::ListView> lst, Controls::ListViewItem item);
        using OnListViewItemCheckedHandler  = void (*)(Reference<Controls::ListView> lst, Controls::ListViewItem item);
        using OnListViewItemPressedHandler  = void (*)(Reference<Controls::ListView> lst, Controls::ListViewItem item);
        using OnListViewCurrentItemChangedHandler =
              void (*)(Reference<Controls::ListView> lst, Controls::ListViewItem item);

        // combobox
        using OnComboBoxCurrentItemChangedHandler = void (*)(Reference<Controls::ComboBox> cbox);

        // TreeView
        using TreeViewItemCompareHandler = int (*)(
              Reference<Controls::TreeView> control,
              const Controls::TreeViewItem& item1,
              const Controls::TreeViewItem& item2);
        using OnTreeViewItemToggleHandler =
              bool (*)(Reference<Controls::TreeView> tree, TreeViewItem& item, bool recursiveCall);
        using OnTreeViewCurrentItemChangedHandler = void (*)(Reference<Controls::TreeView> tree, TreeViewItem& item);
        using OnTreeViewItemPressedHandler        = void (*)(Reference<Controls::TreeView> tree, TreeViewItem& item);

        struct OnButtonPressedInterface
        {
            virtual void OnButtonPressed(Reference<Controls::Button> r) = 0;
        };
        struct OnButtonPressedCallback : public OnButtonPressedInterface
        {
            OnButtonPressedHandler callback;
            virtual void OnButtonPressed(Reference<Controls::Button> r) override
            {
                callback(r);
            };
        };

        struct PaintControlInterface
        {
            virtual void PaintControl(Reference<Controls::Control> control, Renderer& renderer) = 0;
        };
        struct PaintControlCallback : public PaintControlInterface
        {
            PaintControlHandler callback;
            virtual void PaintControl(Reference<Controls::Control> control, Renderer& renderer) override
            {
                callback(control, renderer);
            };
        };

        struct OnEventInterface
        {
            virtual bool OnEvent(Reference<Controls::Control> control, Controls::Event eventType, int controlID) = 0;
        };
        struct OnEventCallback : public OnEventInterface
        {
            OnEventHandler callback;
            virtual bool OnEvent(
                  Reference<Controls::Control> control, Controls::Event eventType, int controlID) override
            {
                return callback(control, eventType, controlID);
            };
        };

        struct OnKeyEventInterface
        {
            virtual bool OnKeyEvent(Reference<Controls::Control> control, Key keyCode, char16 unicodeChar) = 0;
        };
        struct OnKeyEventCallback : public OnKeyEventInterface
        {
            OnKeyEventHandler callback;
            virtual bool OnKeyEvent(Reference<Controls::Control> control, Key keyCode, char16 unicodeChar) override
            {
                return callback(control, keyCode, unicodeChar);
            };
        };

        struct OnCheckInterface
        {
            virtual void OnCheck(Reference<Controls::Control> control, bool value) = 0;
        };
        struct OnCheckCallback : public OnCheckInterface
        {
            OnCheckHandler callback;
            virtual void OnCheck(Reference<Controls::Control> control, bool value) override
            {
                callback(control, value);
            };
        };

        struct OnFocusInterface
        {
            virtual void OnFocus(Reference<Controls::Control> control) = 0;
        };
        struct OnFocusCallback : public OnFocusInterface
        {
            OnFocusHandler callback;
            virtual void OnFocus(Reference<Controls::Control> control) override
            {
                callback(control);
            };
        };

        struct OnLoseFocusInterface
        {
            virtual void OnLoseFocus(Reference<Controls::Control> control) = 0;
        };
        struct OnLoseFocusCallback : public OnLoseFocusInterface
        {
            OnLoseFocusHandler callback;
            virtual void OnLoseFocus(Reference<Controls::Control> control) override
            {
                callback(control);
            };
        };

        struct OnStartInterface
        {
            virtual void OnStart(Reference<Controls::Control> control) = 0;
        };
        struct OnStartCallback : public OnStartInterface
        {
            OnStartHandler callback;
            virtual void OnStart(Reference<Controls::Control> control) override
            {
                callback(control);
            };
        };

        struct OnTextColorInterface
        {
            virtual void OnTextColor(Reference<Controls::Control> ctrl, Character* chars, uint32 len) = 0;
        };
        struct OnTextColorCallback : public OnTextColorInterface
        {
            OnTextColorHandler callback;
            virtual void OnTextColor(Reference<Controls::Control> ctrl, Character* chars, uint32 len) override
            {
                callback(ctrl, chars, len);
            };
        };

        struct OnValidateCharacterInterface
        {
            virtual bool OnValidateCharacter(Reference<Controls::Control> ctrl, char16 character) = 0;
        };
        struct OnValidateCharacterCallback : public OnValidateCharacterInterface
        {
            OnValidateCharacterHandler callback;
            virtual bool OnValidateCharacter(Reference<Controls::Control> ctrl, char16 character) override
            {
                return callback(ctrl, character);
            };
        };

        struct OnTextRightClickInterface
        {
            virtual void OnTextRightClick(Reference<Controls::Control> ctrl, int x, int y) = 0;
        };
        struct OnTextRightClickCallback : public OnTextRightClickInterface
        {
            OnTextRightClickHandler callback;
            virtual void OnTextRightClick(Reference<Controls::Control> ctrl, int x, int y) override
            {
                callback(ctrl, x, y);
            };
        };

        struct OnTreeViewItemToggleInterface
        {
            virtual bool OnTreeViewItemToggle(
                  Reference<Controls::TreeView> tree, TreeViewItem& item, bool recursiveCall) = 0;
        };
        struct OnTreeViewItemToggleCallback : public OnTreeViewItemToggleInterface
        {
            OnTreeViewItemToggleHandler callback;

            virtual bool OnTreeViewItemToggle(
                  Reference<Controls::TreeView> tree, TreeViewItem& item, bool recursiveCall) override
            {
                return callback(tree, item, recursiveCall);
            };
        };

        struct OnAfterSetTextInterface
        {
            virtual void OnAfterSetText(Reference<Controls::Control> control) = 0;
        };
        struct OnAfterSetTextCallback : public OnAfterSetTextInterface
        {
            OnAfterSetTextHandler callback;
            virtual void OnAfterSetText(Reference<Controls::Control> control) override
            {
                callback(control);
            };
        };

        struct ListViewItemCompareInterface
        {
            virtual int CompareItems(
                  Reference<Controls::ListView> control,
                  const Controls::ListViewItem& item1,
                  const Controls::ListViewItem& item2) = 0;
        };
        struct ListViewItemCompareCallback : public ListViewItemCompareInterface
        {
            ListViewItemCompareHandler callback;
            virtual int CompareItems(
                  Reference<Controls::ListView> control,
                  const Controls::ListViewItem& item1,
                  const Controls::ListViewItem& item2) override
            {
                return callback(control, item1, item2);
            };
        };

        struct OnListViewItemSelectedInterface
        {
            virtual void OnListViewItemSelected(Reference<Controls::ListView> lv, Controls::ListViewItem item) = 0;
        };
        struct OnListViewItemSelectedCallback : public OnListViewItemSelectedInterface
        {
            OnListViewItemSelectedHandler callback;
            virtual void OnListViewItemSelected(Reference<Controls::ListView> lv, Controls::ListViewItem item) override
            {
                callback(lv, item);
            };
        };

        struct OnListViewItemCheckedInterface
        {
            virtual void OnListViewItemChecked(Reference<Controls::ListView> lv, Controls::ListViewItem item) = 0;
        };
        struct OnListViewItemCheckedCallback : public OnListViewItemCheckedInterface
        {
            OnListViewItemCheckedHandler callback;
            virtual void OnListViewItemChecked(Reference<Controls::ListView> lv, Controls::ListViewItem item) override
            {
                callback(lv, item);
            };
        };

        struct OnListViewItemPressedInterface
        {
            virtual void OnListViewItemPressed(Reference<Controls::ListView> lv, Controls::ListViewItem item) = 0;
        };
        struct OnListViewItemPressedCallback : public OnListViewItemPressedInterface
        {
            OnListViewItemPressedHandler callback;
            virtual void OnListViewItemPressed(Reference<Controls::ListView> lv, Controls::ListViewItem item) override
            {
                callback(lv, item);
            };
        };

        // OnListViewCurrentItemChangedHandler
        struct OnListViewCurrentItemChangedInterface
        {
            virtual void OnListViewCurrentItemChanged(
                  Reference<Controls::ListView> lv, Controls::ListViewItem item) = 0;
        };
        struct OnListViewCurrentItemChangedCallback : public OnListViewCurrentItemChangedInterface
        {
            OnListViewCurrentItemChangedHandler callback;
            virtual void OnListViewCurrentItemChanged(
                  Reference<Controls::ListView> lv, Controls::ListViewItem item) override
            {
                callback(lv, item);
            };
        };

        // OnListViewCurrentItemChangedHandler
        struct OnComboBoxCurrentItemChangedInterface
        {
            virtual void OnComboBoxCurrentItemChanged(Reference<Controls::ComboBox> cbox) = 0;
        };
        struct OnComboBoxCurrentItemChangedCallback : public OnComboBoxCurrentItemChangedInterface
        {
            OnComboBoxCurrentItemChangedHandler callback;
            virtual void OnComboBoxCurrentItemChanged(Reference<Controls::ComboBox> cbox) override
            {
                callback(cbox);
            };
        };

        template <typename I, typename C, typename H>
        class Wrapper
        {
            C callbackObj;

          public:
            I* obj;

          public:
            Wrapper() : obj(nullptr)
            {
            }
            constexpr inline void operator=(I* implementation)
            {
                this->obj = implementation;
            }
            constexpr inline void operator=(H callback)
            {
                this->callbackObj.callback = callback;
                this->obj                  = &this->callbackObj;
            }
        };

        struct Control
        {
            Wrapper<PaintControlInterface, PaintControlCallback, PaintControlHandler> PaintControl;
            Wrapper<OnEventInterface, OnEventCallback, OnEventHandler> OnEvent;
            Wrapper<OnKeyEventInterface, OnKeyEventCallback, OnKeyEventHandler> OnKeyEvent;
            Wrapper<OnFocusInterface, OnFocusCallback, OnFocusHandler> OnFocus;
            Wrapper<OnStartInterface, OnStartCallback, OnStartHandler> OnStart;
            Wrapper<OnLoseFocusInterface, OnLoseFocusCallback, OnLoseFocusHandler> OnLoseFocus;
            Wrapper<OnAfterSetTextInterface, OnAfterSetTextCallback, OnAfterSetTextHandler> OnAfterSetText;
            virtual ~Control()
            {
            }
        };
        struct Button : public Control
        {
            Wrapper<OnButtonPressedInterface, OnButtonPressedCallback, OnButtonPressedHandler> OnButtonPressed;
        };
        struct CheckState : public Control
        {
            Wrapper<OnCheckInterface, OnCheckCallback, OnCheckHandler> OnCheck;
        };
        struct TextControl : public Control
        {
            Wrapper<OnTextColorInterface, OnTextColorCallback, OnTextColorHandler> OnTextColor;
            Wrapper<OnTextRightClickInterface, OnTextRightClickCallback, OnTextRightClickHandler> OnTextRightClick;
            Wrapper<OnValidateCharacterInterface, OnValidateCharacterCallback, OnValidateCharacterHandler>
                  OnValidateCharacter;
        };
        struct ListView : public Control
        {
            Wrapper<ListViewItemCompareInterface, ListViewItemCompareCallback, ListViewItemCompareHandler>
                  ComparereItem;
            Wrapper<OnListViewItemSelectedInterface, OnListViewItemSelectedCallback, OnListViewItemSelectedHandler>
                  OnItemSelected;
            Wrapper<OnListViewItemCheckedInterface, OnListViewItemCheckedCallback, OnListViewItemCheckedHandler>
                  OnItemChecked;
            Wrapper<OnListViewItemPressedInterface, OnListViewItemPressedCallback, OnListViewItemPressedHandler>
                  OnItemPressed;
            Wrapper<
                  OnListViewCurrentItemChangedInterface,
                  OnListViewCurrentItemChangedCallback,
                  OnListViewCurrentItemChangedHandler>
                  OnCurrentItemChanged;
        };

        struct ComboBox : public Control
        {
            Wrapper<
                  OnComboBoxCurrentItemChangedInterface,
                  OnComboBoxCurrentItemChangedCallback,
                  OnComboBoxCurrentItemChangedHandler>
                  OnCurrentItemChanged;
        };

        struct TreeViewItemCompareInterface
        {
            virtual int CompareItems(
                  Reference<Controls::TreeView> control,
                  const Controls::TreeViewItem& item1,
                  const Controls::TreeViewItem& item2) = 0;
        };
        struct TreeViewItemCompareCallback : public TreeViewItemCompareInterface
        {
            TreeViewItemCompareHandler callback;
            virtual int CompareItems(
                  Reference<Controls::TreeView> control,
                  const Controls::TreeViewItem& item1,
                  const Controls::TreeViewItem& item2) override
            {
                return callback(control, item1, item2);
            };
        };

        struct OnTreeViewCurrentItemChangedInterface
        {
            virtual void OnTreeViewCurrentItemChanged(Reference<Controls::TreeView> tree, TreeViewItem& item) = 0;
        };
        struct OnTreeViewCurrentItemChangedCallback : public OnTreeViewCurrentItemChangedInterface
        {
            OnTreeViewCurrentItemChangedHandler callback;

            virtual void OnTreeViewCurrentItemChanged(Reference<Controls::TreeView> tree, TreeViewItem& item) override
            {
                return callback(tree, item);
            };
        };

        struct OnTreeViewItemPressedInterface
        {
            virtual void OnTreeViewItemPressed(Reference<Controls::TreeView> tree, TreeViewItem& item) = 0;
        };
        struct OnTreeViewItemPressedCallback : public OnTreeViewItemPressedInterface
        {
            OnTreeViewItemPressedHandler callback;

            virtual void OnTreeViewItemPressed(Reference<Controls::TreeView> tree, TreeViewItem& item) override
            {
                return callback(tree, item);
            };
        };

        struct TreeView : public Control
        {
            Wrapper<OnTreeViewItemToggleInterface, OnTreeViewItemToggleCallback, OnTreeViewItemToggleHandler>
                  OnItemToggle;
            Wrapper<
                  OnTreeViewCurrentItemChangedInterface,
                  OnTreeViewCurrentItemChangedCallback,
                  OnTreeViewCurrentItemChangedHandler>
                  OnCurrentItemChanged;
            Wrapper<TreeViewItemCompareInterface, TreeViewItemCompareCallback, TreeViewItemCompareHandler> CompareItems;
            Wrapper<OnTreeViewItemPressedInterface, OnTreeViewItemPressedCallback, OnTreeViewItemPressedHandler>
                  OnItemPressed;
        };

    } // namespace Handlers

    class EXPORT Control
    {
      public:
        void* Context;

      private:
        bool RemoveControlByID(uint32 index);
        bool RemoveControlByRef(Reference<Control> control);

      protected:
        bool IsMouseInControl(int x, int y);
        bool SetMargins(int left, int top, int right, int bottom);
        bool ShowToolTip(const ConstString& caption);
        bool ShowToolTip(const ConstString& caption, int x, int y);
        void HideToolTip();
        ControlState GetComponentState(ControlStateFlags flags, bool isHovered, bool isPressedOrSelected);

        Reference<Control> AddChildControl(unique_ptr<Control> control);

        // protected constructor
        Control(void* context, const ConstString& caption, string_view layout, bool computeHotKey);

      public:
        template <typename T>
        Reference<T> AddControl(unique_ptr<T> control)
        {
            return this->AddChildControl(std::move(control)).template ToObjectRef<T>();
        }
        template <typename T, typename... Arguments>
        Reference<T> CreateChildControl(Arguments... args)
        {
            return this->AddControl<T>(unique_ptr<T>(new T(std::forward<Arguments>(args)...)));
        }
        bool RemoveControl(Control* control);

        template <typename T>
        bool RemoveControl(Reference<T>& control)
        {
            if (RemoveControlByRef(control.template ToBase<Controls::Control>()))
            {
                control.Reset();
                return true;
            }
            return false;
        }

        bool IsInitialized();

        // coordonates
        int GetX() const;
        int GetY() const;
        int GetWidth() const;
        int GetHeight() const;
        Graphics::Size GetSize() const;
        Graphics::Size GetClientSize() const;
        Graphics::Point GetAbsolutePosition() const;
        Graphics::Rect GetAbsoluteRectangle() const;
        void MoveTo(int newX, int newY);
        bool Resize(int newWidth, int newHeight);
        void RecomputeLayout();

        // groups
        int GetGroup();
        void SetGroup(int newGroupID);
        void ClearGroup();

        // hot key
        bool SetHotKey(char16 hotKey);
        Input::Key GetHotKey();
        uint32 GetHotKeyTextOffset();
        void ClearHotKey();

        // status
        void SetEnabled(const bool value);
        void SetVisible(const bool value);
        void SetChecked(const bool value);
        bool IsEnabled() const;
        bool IsVisible() const;
        bool IsChecked() const;
        bool HasFocus() const;
        bool IsMouseOver() const;
        ControlState GetState(ControlStateFlags flags) const;

        // childern and parent
        Reference<Control> GetParent();
        Control** GetChildrenList();
        Reference<Control> GetChild(uint32 index);
        Reference<Control> GetFocusedChild();
        uint32 GetChildrenCount();
        bool GetChildIndex(Reference<Control> control, uint32& index);
        bool HasDistantParent(Reference<Control> parent);

        Reference<AppCUI::Application::Config> GetConfig();

        // Events
        void RaiseEvent(Event eventType);
        void RaiseEvent(Event eventType, int ID);

        // focus & expact/pack view
        bool SetFocus();
        void SetControlID(int newID);
        int GetControlID();
        void ExpandView();
        void PackView();

        // Text
        bool SetText(const ConstString& caption, bool updateHotKey = false);
        bool SetText(const Graphics::CharacterBuffer& caption);
        bool SetTextWithHotKey(const ConstString& caption, uint32 hotKeyTextOffset);
        const Graphics::CharacterBuffer& GetText();

        // Scroll bars
        void UpdateHScrollBar(uint64 value, uint64 maxValue);
        void UpdateVScrollBar(uint64 value, uint64 maxValue);
        void SetVScrollBarTopMargin(uint32 space);
        void SetHScrollBarLeftMarging(uint32 space);

        // handlers
        virtual Handlers::Control* Handlers();

        // paint
        virtual void Paint(Graphics::Renderer& renderer);

        // virtual methods
        virtual void OnStart();
        virtual bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar);
        virtual void OnHotKey();
        virtual void OnHotKeyChanged();
        virtual void OnFocusRequested(Reference<Control> control);
        virtual void OnFocus();
        virtual void OnLoseFocus();
        virtual bool OnFrameUpdate();

        virtual void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode);
        virtual void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode);
        virtual bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode);

        virtual bool OnMouseEnter();
        virtual bool OnMouseOver(int x, int y);
        virtual bool OnMouseLeave();
        virtual bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode);

        virtual bool OnEvent(Reference<Control> sender, Event eventType, int controlID);
        virtual bool OnUpdateCommandBar(Application::CommandBar& commandBar);
        virtual void OnUpdateScrollBars();

        virtual bool OnBeforeResize(int newWidth, int newHeight);
        virtual void OnAfterResize(int newWidth, int newHeight);
        virtual bool OnBeforeAddControl(Reference<Control> ctrl);
        virtual void OnAfterAddControl(Reference<Control> ctrl);
        virtual void OnControlRemoved(Reference<Control> ctrl);
        virtual bool OnBeforeSetText(const ConstString& text);
        virtual void OnAfterSetText();

        virtual void OnExpandView(Graphics::Clip& expandedClip);
        virtual void OnPackView();

        virtual ~Control();
    };

    enum class WindowFlags : uint32
    {
        None          = 0,
        Sizeable      = 0x000100,
        NotifyWindow  = 0x000200,
        ErrorWindow   = 0x000400,
        WarningWindow = 0x000800,
        NoCloseButton = 0x001000,
        FixedPosition = 0x004000,
        Maximized     = 0x008000,
        Menu          = 0x010000,
        ProcessReturn = 0x020000,
    };
    enum class WindowControlsBarLayout : uint8
    {
        None               = 0,
        TopBarFromLeft     = 1,
        BottomBarFromLeft  = 2,
        TopBarFromRight    = 3,
        BottomBarFromRight = 4,
    };
    class EXPORT WindowControlsBar
    {
        void* Context;
        WindowControlsBarLayout Layout;
        WindowControlsBar(void* ctx, WindowControlsBarLayout layout) : Context(ctx), Layout(layout)
        {
        }

      public:
        ItemHandle AddCommandItem(const ConstString& name, int ID, const ConstString& toolTip = "");
        ItemHandle AddSingleChoiceItem(
              const ConstString& name, int ID, bool checked, const ConstString& toolTip = string_view());
        ItemHandle AddCheckItem(
              const ConstString& name, int ID, bool checked, const ConstString& toolTip = string_view());
        ItemHandle AddTextItem(const ConstString& caption, const ConstString& toolTip = "");
        bool SetItemText(ItemHandle itemHandle, const ConstString& caption);
        bool SetItemTextWithHotKey(ItemHandle itemHandle, const ConstString& caption, uint32 hotKeyOffset);
        bool SetItemToolTip(ItemHandle itemHandle, const ConstString& toolTipText);
        bool IsItemChecked(ItemHandle itemHandle);
        bool SetItemCheck(ItemHandle itemHandle, bool value);
        bool IsItemVisible(ItemHandle itemHandle);
        bool IsItemShown(ItemHandle itemHandle);
        bool SetItemVisible(ItemHandle itemHandle, bool value);
        friend class Window;
    };
    class EXPORT Window : public Control
    {
        bool ProcessControlBarItem(uint32 index);

      protected:
        Window(const ConstString& caption, string_view layout, WindowFlags windowsFlags);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseOver(int x, int y) override;
        bool OnMouseLeave() override;
        bool OnEvent(Reference<Control> sender, Event eventType, int controlID) override;
        void RemoveMe();

        Dialogs::Result Show();
        Dialogs::Result GetDialogResult();
        bool MaximizeRestore();
        void SetTag(const ConstString& name, const ConstString& toolTipText);
        const Graphics::CharacterBuffer& GetTag();
        void SetCreationProcessDetails(const ConstString& creationProcess);
        const Graphics::CharacterBuffer& GetCreationProcess();
        void AddNote(const ConstString& note);
        const Graphics::CharacterBuffer& GetNote(uint32 index) const;
        bool UpdateNote(uint32 index, const ConstString& note);
        uint32 GetNotesCount() const;
        const std::vector<Graphics::CharacterBuffer>& GetNotes() const;
        bool RemoveNote(uint32 index);
        bool OnBeforeResize(int newWidth, int newHeight) override;
        void OnAfterResize(int newWidth, int newHeight) override;
        bool CenterScreen();
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnHotKeyChanged() override;
        bool Exit(Dialogs::Result dialogResult = Dialogs::Result::None);
        bool IsWindowInResizeMode();
        bool EnableResizeMode();

        Reference<Menu> AddMenu(const ConstString& name);
        WindowControlsBar GetControlBar(WindowControlsBarLayout layout);

        virtual ~Window();

        friend Factory::Window;
        friend Control;
    };
    class EXPORT Label : public Control
    {
        Label(const ConstString& caption, string_view layout);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        friend Factory::Label;
        friend Control;
    };
    enum class ButtonFlags : uint32
    {
        None = 0,
        Flat = 0x000100,
    };
    class EXPORT Button : public Control
    {
      protected:
        Button(const ConstString& caption, string_view layout, int controlID, ButtonFlags flags);

      public:
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnHotKey() override;
        bool OnMouseEnter() override;
        bool OnMouseLeave() override;

        // handlers covariant
        Handlers::Button* Handlers() override;

        friend Factory::Button;
        friend Control;
    };
    class EXPORT CheckBox : public Control
    {
      protected:
        CheckBox(const ConstString& caption, string_view layout, int controlID);

      public:
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnHotKey() override;
        bool OnMouseEnter() override;
        bool OnMouseLeave() override;

        // handlers covariant
        Handlers::CheckState* Handlers() override;

        friend Factory::CheckBox;
        friend Control;
    };
    class EXPORT RadioBox : public Control
    {
      protected:
        RadioBox(const ConstString& caption, string_view layout, int groupID, int controlID, bool checked);

      public:
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnHotKey() override;
        bool OnMouseEnter() override;
        bool OnMouseLeave() override;

        // handlers covariant
        Handlers::CheckState* Handlers() override;

        friend Factory::RadioBox;
        friend Control;
    };
    enum class SplitterFlags : uint32
    {
        Horizontal         = 0,
        Vertical           = 0x000100,
        AutoCollapsePanel1 = 0x000200,
        AutoCollapsePanel2 = 0x000400,
    };
    class EXPORT Splitter : public Control
    {
      protected:
        Splitter(string_view layout, SplitterFlags flags = SplitterFlags::Horizontal);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        bool SetFirstPanelSize(uint32 newSize);
        bool SetSecondPanelSize(uint32 newSize);
        bool SetDefaultPanelSize(uint32 newSize);
        bool HideSecondPanel();
        bool MaximizeSecondPanel();
        void OnAfterResize(int newWidth, int newHeight) override;
        void OnFocus() override;
        void OnLoseFocus() override;
        void OnFocusRequested(Reference<Control> control) override;
        bool OnBeforeAddControl(Reference<Control> ctrl) override;
        void OnAfterAddControl(Reference<Control> ctrl) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseOver(int x, int y) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseEnter() override;
        bool OnMouseLeave() override;

        uint32 GetFirstPanelSize();
        uint32 GetSecondPanelSize();
        bool SetPanel1Bounderies(uint32 minSize = 0, uint32 maxSize = 0xFFFFFFFF);
        bool SetPanel2Bounderies(uint32 minSize = 0, uint32 maxSize = 0xFFFFFFFF);

        virtual ~Splitter();

        friend Factory::Splitter;
        friend Control;
    };
    class EXPORT Password : public Control
    {
      protected:
        Password(const ConstString& caption, string_view layout);

      public:
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        bool OnMouseEnter() override;
        bool OnMouseLeave() override;

        friend Factory::Password;
        friend Control;
    };
    class EXPORT Panel : public Control
    {
      protected:
        Panel(const ConstString& caption, string_view layout);

      public:
        void Paint(Graphics::Renderer& renderer) override;

        friend Factory::Panel;
        friend Control;
    };
    enum class TextFieldFlags : uint32
    {
        None                     = 0,
        ProcessEnter             = 0x000100,
        Readonly                 = 0x000200,
        SyntaxHighlighting       = 0x000400,
        DisableAutoSelectOnFocus = 0x000800,
    };
    class EXPORT TextField : public Control
    {
      protected:
        TextField(const ConstString& caption, string_view layout, TextFieldFlags flags);

      public:
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnAfterSetText() override;
        void Paint(Graphics::Renderer& renderer) override;
        void OnFocus() override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseEnter() override;
        bool OnMouseLeave() override;
        void OnAfterResize(int newWidth, int newHeight) override;
        bool OnEvent(Reference<Control> sender, Event eventType, int controlID) override;

        // handlers covariant
        Handlers::TextControl* Handlers() override;

        // selection
        void SelectAll();
        void ClearSelection();
        bool HasSelection() const;
        bool GetSelection(uint32& start, uint32& size) const;

        // clipboard
        void CopyToClipboard(bool deleteSelectionAfterCopy);
        void PasteFromClipboard();

        virtual ~TextField();

        friend Factory::TextField;
        friend Control;
    };
    enum class TextAreaFlags : uint32
    {
        None                     = 0x000000,
        Border                   = 0x000100,
        ShowLineNumbers          = 0x000200,
        ProcessTabKey            = 0x000400,
        Readonly                 = 0x000800,
        ScrollBars               = 0x001000,
        SyntaxHighlighting       = 0x002000,
        DisableAutoSelectOnFocus = 0x004000,
    };
    class EXPORT TextArea : public Control
    {
      protected:
        TextArea(const ConstString& caption, string_view layout, TextAreaFlags flags);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        bool OnEvent(Reference<Control> /*sender*/, Event eventType, int ID) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnUpdateScrollBars() override;
        void OnFocus() override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode) override;
        bool OnMouseEnter() override;
        bool OnMouseLeave() override;
        void OnAfterResize(int newWidth, int newHeight) override;
        void OnAfterSetText() override;
        void SetReadOnly(bool value);
        bool IsReadOnly();
        bool HasSelection() const;
        bool GetSelection(uint32& start, uint32& size) const;

        void SetTabCharacter(char tabCharacter);
        virtual ~TextArea();

        // handlers covariant
        Handlers::TextControl* Handlers() override;

        friend Factory::TextArea;
        friend Control;
    };
    enum class TabFlags : uint32
    {
        TopTabs               = 0x000000, // default mode
        BottomTabs            = 0x000100,
        LeftTabs              = 0x000200,
        ListView              = 0x000300,
        HideTabs              = 0x000400,
        TransparentBackground = 0x001000,
        TabsBar               = 0x002000,
    };
    class EXPORT TabPage : public Control
    {
      protected:
        TabPage(const ConstString& caption);
        TabPage(const ConstString& caption, int32 controlID);

      public:
        bool OnBeforeResize(int newWidth, int newHeight);

        friend Factory::TabPage;
        friend Control;
    };
    class EXPORT Tab : public Control
    {
      protected:
        Tab(string_view layout, TabFlags flags, uint32 tabPageSize);

      public:
        bool SetCurrentTabPageByIndex(uint32 index, bool setFocus = false);
        bool GoToNextTabPage();
        bool GoToPreviousTabPage();
        bool SetCurrentTabPageByRef(Reference<Control> page, bool setFocus = false);
        template <typename T>
        inline bool SetCurrentTabPage(Reference<T> page)
        {
            return SetCurrentTabPageByRef(page.template ToBase<Control>());
        }
        bool SetTabPageTitleSize(uint32 newSize);
        bool SetTabPageName(uint32 index, const ConstString& name);
        void OnAfterResize(int newWidth, int newHeight) override;
        void OnFocus() override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseLeave() override;
        bool OnMouseOver(int x, int y) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnAfterAddControl(Reference<Control> ctrl) override;
        void Paint(Graphics::Renderer& renderer) override;
        Reference<Control> GetCurrentTab();

        friend Factory::Tab;
        friend Control;
    };
    enum class UserControlFlags : uint32
    {
        /* 0 -> 0x40 (GATTR) */
        None                    = 0x000000,
        ShowVerticalScrollBar   = 0x000100,
        ShowHorizontalScrollBar = 0x000200,
        ScrollBarOutsideControl = 0x000400,
    };
    class EXPORT UserControl : public Control
    {
      protected:
        UserControl(const ConstString& caption, string_view layout, UserControlFlags flags = UserControlFlags::None);
        UserControl(string_view layout, UserControlFlags flags = UserControlFlags::None);
    };
    enum class ViewerFlags : uint32
    {
        /* 0 -> 0x40 (GATTR) */
        None          = 0x000000,
        Border        = 0x000100,
        HideScrollBar = 0x000200
    };
    class EXPORT CanvasViewer : public Control
    {
      protected:
        CanvasViewer(
              const ConstString& caption,
              string_view layout,
              uint32 canvasWidth,
              uint32 canvasHeight,
              ViewerFlags flags);

      public:
        ~CanvasViewer();
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        bool OnMouseLeave() override;
        bool OnMouseEnter() override;
        bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnUpdateScrollBars() override;
        Reference<Graphics::Canvas> GetCanvas();

        friend Factory::CanvasViewer;
        friend Control;
    };
    class EXPORT ImageView : public CanvasViewer
    {
      protected:
        ImageView(const ConstString& caption, string_view layout, ViewerFlags flags);

      public:
        bool SetImage(
              const Graphics::Image& img, Graphics::ImageRenderingMethod method, Graphics::ImageScaleMethod scale);

        friend Factory::ImageView;
        friend Control;
    };

    class EXPORT Column
    {
        void* context;
        uint32 index;
        Column(void* _context, uint32 _index) : context(_context), index(_index)
        {
        }

      public:
        bool IsValid() const;
        bool SetText(const ConstString& text);
        const Graphics::CharacterBuffer& GetText() const;
        bool SetAlignament(Graphics::TextAlignament Align);
        bool SetWidth(uint32 width);
        bool SetWidth(float percentage);
        bool SetWidth(double percentage);
        bool SetSearchable(bool searchable);
        bool SetClipboardCopyable(bool clipboardCopyable);
        bool IsColumnValueSearchable() const;
        bool IsColumnValueCopyable() const;
        bool SetVisible(bool value);
        uint32 GetWidth() const;

        friend class ColumnsHeaderView;
    };
    enum class ColumnsHeaderViewFlags : uint32
    {
        None           = 0,
        Clickable      = 0x00001,
        Sortable       = 0x00002,
        HideSeparators = 0x00004,
        FixedSized     = 0x00008,
        HideHeader     = 0x00010,
    };
    enum class CopyClipboardFormat : uint8
    {
        TextWithTabs = 0,
        CSV,
        HTML
    };
    enum class CopyClipboardFlags : uint32
    {
        None       = 0,
        CopyHeader = 0x00000001,
    };
    class EXPORT ColumnsHeaderView : public Control
    {
      public:
        class TableBuilder
        {
            void* Context;
            UnicodeStringBuilder& output;
            uint8 state;

          public:
            TableBuilder(ColumnsHeaderView* obj, UnicodeStringBuilder& output);
            bool Start();
            bool AddNewRow();
            bool AddString(uint32 columnIndex, ConstString text);
            bool Finalize();
        };

      protected:
        ColumnsHeaderView(
              string_view layout, std::initializer_list<ConstString> columnsList, ColumnsHeaderViewFlags flags);
        ColumnsHeaderView(void* context, string_view layout);
        bool HeaderHasMouseCaption() const;
        bool SetColumnClipRect(Graphics::Renderer& renderer, uint32 columnIndex);

      public:
        // virtual methods
        virtual void OnColumnClicked(uint32 columnIndex)               = 0;
        virtual Graphics::Rect GetHeaderLayout()                       = 0;
        virtual uint32 ComputeColumnsPreferedWidth(uint32 columnIndex) = 0;

      public:
        bool AddColumns(std::initializer_list<ConstString> list);
        Column AddColumn(const ConstString columnFormat);
        Column GetColumn(uint32 index);
        uint32 GetColumnCount() const;
        void DeleteAllColumns();
        void DeleteColumn(uint32 columnIndex);
        void SetFrozenColumnsCount(uint32 count = 0);
        std::optional<uint32> GetSortColumnIndex() const;
        Column GetSortColumn();

        void SetClipboardFormat(CopyClipboardFormat format, CopyClipboardFlags flags);

        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseOver(int x, int y) override;
        bool OnMouseLeave() override;
        void OnLoseFocus() override;
        void OnAfterResize(int newWidth, int newHeight) override;

        virtual ~ColumnsHeaderView();
        friend Control;
    };

    enum class ListViewFlags : uint32
    {
        None                          = 0,
        HideColumns                   = 0x000100,
        CheckBoxes                    = 0x000200,
        HideColumnsSeparator          = 0x000400,
        Sortable                      = 0x000800,
        ItemSeparators                = 0x001000,
        HideCurrentItemWhenNotFocused = 0x002000,
        AllowMultipleItemsSelection   = 0x004000,
        SearchMode                    = 0x008000,
        HideSearchBar                 = 0x010000,
        HideBorder                    = 0x020000,
        HideScrollBar                 = 0x040000,
        PopupSearchBar                = 0x080000
    };

    class EXPORT ListView : public ColumnsHeaderView
    {
      protected:
        ListView(string_view layout, std::initializer_list<ConstString> columns, ListViewFlags flags);

        // Columns header view interface
        void OnColumnClicked(uint32 columnIndex) override;
        Graphics::Rect GetHeaderLayout() override;
        uint32 ComputeColumnsPreferedWidth(uint32 columnIndex) override;

      public:
        bool Reserve(uint32 itemsCount);
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode) override;

        void OnFocus() override;
        void OnUpdateScrollBars() override;

        // Items
        ListViewItem AddItem(const ConstString& text);
        ListViewItem AddItem(std::initializer_list<ConstString> values);
        void AddItems(std::initializer_list<std::initializer_list<ConstString>> items);
        ListViewItem GetItem(uint32 index);
        ListViewItem GetCurrentItem();
        void SelectAllItems();
        void UnSelectAllItems();
        void CheckAllItems();
        void UncheckAllItems();
        void DeleteAllItems();
        uint32 GetItemsCount();
        uint32 GetCheckedItemsCount();
        bool SetCurrentItem(ListViewItem item);
        void SetSearchString(const ConstString& text);

        // sort
        bool Sort();
        bool Sort(uint32 columnIndex, SortDirection direction);

        // handlers covariant
        Handlers::ListView* Handlers() override;

        virtual ~ListView();

        friend Factory::ListView;
        friend Control;
    };

    class EXPORT ComboBox : public Control
    {
      private:
        GenericRef GetItemDataAsPointer(uint32 index) const;
        bool SetItemDataAsPointer(uint32 index, GenericRef obj);
        bool AddItem(const ConstString& caption, GenericRef userData);

      protected:
        ComboBox(string_view layout, const ConstString& text, char itemsSeparator);

      public:
        static const uint32 NO_ITEM_SELECTED = 0xFFFFFFFF;

        inline uint64 GetCurrentItemUserData(uint64 errorValue) const
        {
            return GetItemUserData(GetCurrentItemIndex(), errorValue);
        }
        template <typename T>
        inline Reference<T> GetCurrentItemUserData() const
        {
            return GetItemDataAsPointer(GetCurrentItemIndex()).ToReference<T>();
        }

        uint32 GetItemsCount() const;
        uint32 GetCurrentItemIndex() const;
        const Graphics::CharacterBuffer& GetCurrentItemText();

        uint64 GetItemUserData(uint32 index, uint64 errorValue) const;
        template <typename T>
        inline Reference<T> GetItemUserData(uint32 index) const
        {
            return GetItemDataAsPointer(index).ToReference<T>();
        }

        const Graphics::CharacterBuffer& GetItemText(uint32 index);

        bool SetItemUserData(uint32 index, uint64 userData);
        template <typename T>
        inline bool SetItemUserData(uint32 index, Reference<T> userData)
        {
            return SetItemDataAsPointer(index, userData.ToGenericRef());
        }
        bool SetCurentItemIndex(uint32 index);
        void SetNoIndexSelected();

        template <typename T>
        inline bool AddItem(const ConstString& caption, Reference<T> obj)
        {
            return AddItem(caption, obj.ToGenericRef());
        }
        bool AddItem(const ConstString& caption, uint64 usedData);
        inline bool AddItem(const ConstString& caption)
        {
            return AddItem(caption, GenericRef(nullptr));
        }

        bool AddSeparator(const ConstString& caption = "");
        void DeleteAllItems();

        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnHotKey() override;
        bool OnMouseLeave() override;
        bool OnMouseEnter() override;
        bool OnMouseOver(int x, int y) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode) override;
        void Paint(Graphics::Renderer& renderer) override;
        void OnExpandView(Graphics::Clip& expandedClip) override;
        void OnPackView() override;

        // handlers covariant
        Handlers::ComboBox* Handlers() override;

        virtual ~ComboBox();

        friend Factory::ComboBox;
        friend Control;
    };

    class EXPORT Menu
    {
      public:
        void* Context;

        Menu();
        Menu(const Menu& obj) = delete;
        ~Menu();

        ItemHandle AddCommandItem(const ConstString& text, int CommandID, Input::Key shortcutKey = Input::Key::None);
        ItemHandle AddCheckItem(
              const ConstString& text, int CommandID, bool checked = false, Input::Key shortcutKey = Input::Key::None);
        ItemHandle AddRadioItem(
              const ConstString& text, int CommandID, bool checked = false, Input::Key shortcutKey = Input::Key::None);
        ItemHandle AddSeparator();
        ItemHandle AddSubMenu(const ConstString& text);

        Reference<Menu> GetSubMenu(ItemHandle menuItem);

        bool SetEnable(ItemHandle menuItem, bool status);
        bool SetChecked(ItemHandle menuItem, bool status);

        void Show(int x, int y, const Graphics::Size& maxSize = { 0, 0 });
        void Show(Reference<Control> parent, int relativeX, int relativeY, const Graphics::Size& maxSize = { 0, 0 });

        bool ProcessShortcutKey(Input::Key keyCode);
    };

    class EXPORT NumericSelector : public Control
    {
      protected:
        NumericSelector(const int64 minValue, const int64 maxValue, int64 value, string_view layout);

      public:
        int64 GetValue() const;
        void SetValue(int64 value);
        void SetMinValue(int64 minValue);
        void SetMaxValue(int64 maxValue);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode) override;
        bool OnMouseEnter() override;
        bool OnMouseLeave() override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseOver(int x, int y) override;
        void OnLoseFocus() override;

        friend Factory::NumericSelector;
        friend Control;
    };

    class EXPORT Desktop : public Control
    {
      protected:
        Desktop();

      public:
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;

        friend Factory::Desktop;
        friend Control;
    };

    class EXPORT SingleApp : public Desktop
    {
    };

    enum class TreeViewFlags : uint32
    {
        None                            = 0x000000,
        HideColumns                     = 0x000100, // not implemented
        HideBorder                      = 0x000200,
        HideColumnsSeparator            = 0x000400, // not implemented
        Sortable                        = 0x000800,
        DynamicallyPopulateNodeChildren = 0x001000,
        HideScrollBar                   = 0x002000,
        Searchable                      = 0x004000, // shows all elements highlighting the ones matching
        FilterSearch                    = 0x008000, // filters elements from view
        HideSearchBar                   = 0x010000, // disables FilterMode & SearchMode
        // Reserved_020000                 = 0x020000,
        // Reserved_040000                 = 0x040000,
        // Reserved_080000                 = 0x080000,
        // Reserved_100000                 = 0x100000,
        // Reserved_200000                 = 0x200000,
        // Reserved_400000                 = 0x400000,
        // Reserved_800000                 = 0x800000
    };

    class EXPORT TreeViewItem
    {
      private:
        void* obj;
        ItemHandle handle;

        GenericRef GetItemDataAsPointer() const;
        bool SetItemDataAsPointer(GenericRef ref);

        TreeViewItem(void* _obj, ItemHandle _handle) : obj(_obj), handle(_handle)
        {
        }

      public:
        enum class Type : uint16
        {
            Normal             = 0,
            Highlighted        = 1,
            GrayedOut          = 2,
            ErrorInformation   = 3,
            WarningInformation = 4,
            Emphasized_1       = 5,
            Emphasized_2       = 6,
            Category           = 7,
            Colored            = 8
        };

      public:
        TreeViewItem() : obj(nullptr), handle(InvalidItemHandle)
        {
        }

        inline bool IsValid() const
        {
            return obj != nullptr;
        }

        TreeViewItem AddChild(ConstString name, bool isExpandable = false);
        bool SetText(ConstString name);
        const AppCUI::Graphics::CharacterBuffer& GetText() const;
        bool SetValues(const std::initializer_list<ConstString> values);
        bool SetText(uint32 subItemIndex, const ConstString& text);
        const Graphics::CharacterBuffer& GetText(uint32 subItemIndex) const;

        bool SetData(uint64 value);
        uint64 GetData(uint64 errorValue) const;
        bool SetType(TreeViewItem::Type type);
        bool SetColor(const Graphics::ColorPair& color);
        bool SetCurrent();
        bool IsCurrent() const;
        bool SetFolding(bool expanded);
        bool IsFolded();
        bool SetExpandable(bool expandable);
        bool IsExpandable() const;
        uint32 GetChildrenCount() const;
        TreeViewItem GetChild(uint32 index);
        bool DeleteChildren();
        ItemHandle GetHandle() const;
        bool Toggle(bool recursiveCall = false);
        bool ToggleRecursively();
        bool Fold();
        bool Unfold();
        bool FoldAll();
        bool UnfoldAll();
        TreeViewItem GetParent() const;
        uint32 GetPriority() const;
        bool SetPriority(uint32 priority) const;

        template <typename T>
        constexpr inline bool SetData(Reference<T> obj)
        {
            return this->SetItemDataAsPointer(obj.ToGenericRef());
        }

        template <typename T>
        constexpr inline Reference<T> GetData() const
        {
            return this->GetItemDataAsPointer().ToReference<T>();
        }

        inline bool operator==(const TreeViewItem& other) const
        {
            return obj == other.obj && handle == other.handle;
        }

      public:
        friend TreeView;
    };

    class EXPORT TreeView : public ColumnsHeaderView
    {
      public:
        const static auto RootHandle = InvalidItemHandle;

      protected:
        TreeView(
              string_view layout,
              std::initializer_list<ConstString> columns,
              TreeViewFlags flags = TreeViewFlags::None);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnFocus() override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode) override;
        bool OnMouseOver(int x, int y) override;
        void OnUpdateScrollBars() override;
        void OnAfterResize(int newWidth, int newHeight) override;

        // columns header view
        void OnColumnClicked(uint32 columnIndex) override;
        Graphics::Rect GetHeaderLayout() override;
        uint32 ComputeColumnsPreferedWidth(uint32 columnIndex) override;

        // handlers covariant
        Handlers::TreeView* Handlers() override;

        // items
        TreeViewItem GetCurrentItem();
        bool RemoveItem(TreeViewItem& item);
        bool ClearItems();
        TreeViewItem GetItemByIndex(const uint32 index);
        uint32 GetItemsCount() const;
        TreeViewItem GetItemByHandle(ItemHandle handle);
        TreeViewItem AddItem(ConstString name, bool isExpandable = false);

        bool Sort();
        bool Sort(uint32 columnIndex, SortDirection direction);

      private:
        friend Factory::TreeView;
        friend TreeViewItem; // TODO: remove!
        friend Control;
    };

    enum class GridFlags : uint32
    {
        None                  = 0x000000,
        HideHorizontalLines   = 0x000100,
        HideVerticalLines     = 0x000200,
        HideBoxes             = 0x000400,
        HideHoveredCell       = 0x000800,
        HideSelectedCell      = 0x001000,
        TransparentBackground = 0x002000,
        DisableZoom           = 0x004000,
        DisableMove           = 0x008000,
        Sort                  = 0x010000,
        DisableDuplicates     = 0x020000,
        Filter                = 0x040000
    };

    class EXPORT Grid : public Control
    {
      protected:
        Grid(string_view layout, uint32 columnsNo, uint32 rowsNo, GridFlags flags);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode) override;
        bool OnMouseOver(int x, int y) override;
        bool OnMouseLeave() override;
        void OnLoseFocus() override;
        bool OnEvent(Controls::Reference<Control>, Event eventType, int controlID) override;

        uint32 GetCellsCount() const;
        void SetGridDimensions(const Graphics::Size& dimensions);
        void SetFilterOnCurrentColumn(const std::u16string& filter);
        Graphics::Size GetGridDimensions() const;
        bool UpdateCell(
              uint32 index,
              ConstString content,
              Graphics::TextAlignament textAlignment = Graphics::TextAlignament::Left,
              bool                                   = false);
        bool UpdateCell(
              uint32 x,
              uint32 y,
              ConstString content,
              Graphics::TextAlignament textAlignment = Graphics::TextAlignament::Left,
              bool                                   = false);
        const ConstString GetSeparator() const;
        void SetSeparator(ConstString separator);
        bool UpdateHeaderValues(
              const vector<ConstString>& headerValues,
              Graphics::TextAlignament textAlignment = Graphics::TextAlignament::Left);
        AppCUI::Graphics::Point GetHoveredLocation() const;
        AppCUI::Graphics::Point GetSelectionLocationsStart() const;
        AppCUI::Graphics::Point GetSelectionLocationsEnd() const;
        void SetDefaultHeaderValues();
        void ToggleHorizontalLines();
        void ToggleVerticalLines();
        /// Sorts the rows (with GridFlags::Sort) by the column sorted last - a click on a header sorts by that column -
        /// or by the first column if none was. Every cell of a row moves with it. The grid itself never sorts the rows
        /// it is given until a header is clicked or Sort is called.
        void Sort();
        void Filter();
        /// The text of the cell at column `x`, row `y` (as shown, after sorting / filtering); std::nullopt outside the
        /// grid.
        std::optional<std::string> GetCellContent(uint32 x, uint32 y) const;
        std::optional<std::string> GetSelectedCellContent();
        std::optional<std::pair<std::string, std::vector<std::string>>> GetSelectedColumnContent();

      private:
        friend Factory::Grid;
        friend Control;
    };

    enum class PropertyListFlags : uint32
    {
        None           = 0x000000,
        Border         = 0x000100,
        ReadOnly       = 0x000200,
        HideCategories = 0x000400,
    };
    class EXPORT PropertyList : public Control
    {
      protected:
        PropertyList(
              string_view layout,
              Reference<PropertiesInterface> object,
              PropertyListFlags flags = PropertyListFlags::None);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        void OnAfterResize(int newWidth, int newHeight) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnMouseReleased(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseDrag(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode) override;
        bool OnMouseOver(int x, int y) override;
        bool OnMouseLeave() override;
        void OnUpdateScrollBars() override;

        void SetObject(Reference<PropertiesInterface> object);

        std::optional<uint32> GetCurrentItemID();
        string_view GetCurrentItemName();
        string_view GetCurrentItemCategory();

        virtual ~PropertyList();

      private:
        friend Factory::PropertyList;
        friend Control;
    };
    enum class KeySelectorFlags : uint32
    {
        None          = 0x000000,
        ProcessTab    = 0x000100,
        ProcessReturn = 0x000200,
        ProcessEscape = 0x000400,
        ReadOnly      = 0x000800,
    };
    class EXPORT KeySelector : public Control
    {
      protected:
        KeySelector(
              string_view layout,
              Input::Key keyCode     = Input::Key::None,
              KeySelectorFlags flags = KeySelectorFlags::None);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        bool OnMouseEnter() override;
        bool OnMouseLeave() override;
        virtual ~KeySelector();

        void SetSelectedKey(Input::Key keyCode);
        Input::Key GetSelectedKey();

        friend Factory::KeySelector;
        friend Control;
    };
    class EXPORT ColorPicker : public Control
    {
      protected:
        ColorPicker(string_view layout, Graphics::Color color);

      public:
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        void OnHotKey() override;
        bool OnMouseLeave() override;
        bool OnMouseEnter() override;
        bool OnMouseOver(int x, int y) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        void OnExpandView(Graphics::Clip& expandedClip) override;
        void OnPackView() override;
        virtual ~ColorPicker();

        void SetColor(Graphics::Color color);
        Graphics::Color GetColor();

        friend Factory::ColorPicker;
        friend Control;
    };
    class EXPORT CharacterTable : public Control
    {
      protected:
        CharacterTable(string_view layout);

      public:
        virtual ~CharacterTable();
        void Paint(Graphics::Renderer& renderer) override;
        bool OnKeyEvent(Input::Key keyCode, char16 UnicodeChar) override;
        bool OnMouseLeave() override;
        bool OnMouseEnter() override;
        bool OnMouseOver(int x, int y) override;
        void OnMousePressed(int x, int y, Input::MouseButton button, Input::Key keyCode) override;
        bool OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode) override;
        void OnUpdateScrollBars() override;

        void SetCharacter(char16 character);
        char16 GetCharacter();

        friend Factory::CharacterTable;
        friend Control;
    };

    namespace Factory
    {
        class EXPORT Label
        {
            Label() = delete;

          public:
            static Reference<Controls::Label> Create(
                  Controls::Control* parent, const ConstString& caption, string_view layout);
            static Reference<Controls::Label> Create(
                  Controls::Control& parent, const ConstString& caption, string_view layout);
            static Pointer<Controls::Label> Create(const ConstString& caption, string_view layout);
        };
        class EXPORT Button
        {
            Button() = delete;

          public:
            static Reference<Controls::Button> Create(
                  Controls::Control* parent,
                  const ConstString& caption,
                  string_view layout,
                  int controlID     = 0,
                  ButtonFlags flags = ButtonFlags::None);
            static Reference<Controls::Button> Create(
                  Controls::Control& parent,
                  const ConstString& caption,
                  string_view layout,
                  int controlID     = 0,
                  ButtonFlags flags = ButtonFlags::None);
            static Pointer<Controls::Button> Create(
                  const ConstString& caption,
                  string_view layout,
                  int controlID               = 0,
                  Controls::ButtonFlags flags = Controls::ButtonFlags::None);
        };
        class EXPORT Password
        {
            Password() = delete;

          public:
            static Reference<Controls::Password> Create(
                  Controls::Control* parent, const ConstString& caption, string_view layout);
            static Reference<Controls::Password> Create(
                  Controls::Control& parent, const ConstString& caption, string_view layout);
            static Pointer<Controls::Password> Create(const ConstString& caption, string_view layout);
        };
        class EXPORT CheckBox
        {
            CheckBox() = delete;

          public:
            static Reference<Controls::CheckBox> Create(
                  Controls::Control* parent, const ConstString& caption, string_view layout, int controlID = 0);
            static Reference<Controls::CheckBox> Create(
                  Controls::Control& parent, const ConstString& caption, string_view layout, int controlID = 0);
            static Pointer<Controls::CheckBox> Create(
                  const ConstString& caption, string_view layout, int controlID = 0);
        };
        class EXPORT RadioBox
        {
            RadioBox() = delete;

          public:
            static Pointer<Controls::RadioBox> Create(
                  const ConstString& caption, string_view layout, int groupID, int controlID = 0, bool checked = false);
            static Reference<Controls::RadioBox> Create(
                  Controls::Control* parent,
                  const ConstString& caption,
                  string_view layout,
                  int groupID,
                  int controlID = 0,
                  bool checked  = false);
            static Reference<Controls::RadioBox> Create(
                  Controls::Control& parent,
                  const ConstString& caption,
                  string_view layout,
                  int groupID,
                  int controlID = 0,
                  bool checked  = false);
        };
        class EXPORT Splitter
        {
            Splitter() = delete;

          public:
            static Reference<Controls::Splitter> Create(
                  Controls::Control* parent, string_view layout, SplitterFlags flags = SplitterFlags::Horizontal);
            static Reference<Controls::Splitter> Create(
                  Controls::Control& parent, string_view layout, SplitterFlags flags = SplitterFlags::Horizontal);
            static Pointer<Controls::Splitter> Create(
                  string_view layout, SplitterFlags flags = SplitterFlags::Horizontal);
        };
        class EXPORT Panel
        {
            Panel() = delete;

          public:
            static Reference<Controls::Panel> Create(
                  Controls::Control* parent, const ConstString& caption, string_view layout);
            static Reference<Controls::Panel> Create(
                  Controls::Control& parent, const ConstString& caption, string_view layout);
            static Pointer<Controls::Panel> Create(const ConstString& caption, string_view layout);
            static Reference<Controls::Panel> Create(Controls::Control* parent, string_view layout);
            static Reference<Controls::Panel> Create(Controls::Control& parent, string_view layout);
            static Pointer<Controls::Panel> Create(string_view layout);
        };
        class EXPORT TextField
        {
            TextField() = delete;

          public:
            static Reference<Controls::TextField> Create(
                  Controls::Control* parent,
                  const ConstString& caption,
                  string_view layout,
                  Controls::TextFieldFlags flags = Controls::TextFieldFlags::None);
            static Reference<Controls::TextField> Create(
                  Controls::Control& parent,
                  const ConstString& caption,
                  string_view layout,
                  Controls::TextFieldFlags flags = Controls::TextFieldFlags::None);
            static Pointer<Controls::TextField> Create(
                  const ConstString& caption,
                  string_view layout,
                  Controls::TextFieldFlags flags = Controls::TextFieldFlags::None);
        };
        class EXPORT TextArea
        {
            TextArea() = delete;

          public:
            static Reference<Controls::TextArea> Create(
                  Controls::Control* parent,
                  const ConstString& caption,
                  string_view layout,
                  Controls::TextAreaFlags flags = Controls::TextAreaFlags::None);
            static Reference<Controls::TextArea> Create(
                  Controls::Control& parent,
                  const ConstString& caption,
                  string_view layout,
                  Controls::TextAreaFlags flags = Controls::TextAreaFlags::None);
            static Pointer<Controls::TextArea> Create(
                  const ConstString& caption,
                  string_view layout,
                  Controls::TextAreaFlags flags = Controls::TextAreaFlags::None);
        };
        class EXPORT TabPage
        {
            TabPage() = delete;

          public:
            static Reference<Controls::TabPage> Create(
                  Controls::Control* parent, const ConstString& caption, int32 controlID = 0);
            static Reference<Controls::TabPage> Create(
                  Controls::Control& parent, const ConstString& caption, int32 controlID = 0);
            static Pointer<Controls::TabPage> Create(const ConstString& caption, int32 controlID = 0);
        };
        class EXPORT Tab
        {
            Tab() = delete;

          public:
            static Reference<Controls::Tab> Create(
                  Controls::Control* parent,
                  string_view layout,
                  Controls::TabFlags flags = Controls::TabFlags::TopTabs,
                  uint32 tabPageSize       = 16);
            static Reference<Controls::Tab> Create(
                  Controls::Control& parent,
                  string_view layout,
                  Controls::TabFlags flags = Controls::TabFlags::TopTabs,
                  uint32 tabPageSize       = 16);
            static Pointer<Controls::Tab> Create(
                  string_view layout, Controls::TabFlags flags = Controls::TabFlags::TopTabs, uint32 tabPageSize = 16);
        };
        class EXPORT CanvasViewer
        {
            CanvasViewer() = delete;

          public:
            static Reference<Controls::CanvasViewer> Create(
                  Controls::Control* parent,
                  string_view layout,
                  uint32 canvasWidth,
                  uint32 canvasHeight,
                  Controls::ViewerFlags flags = Controls::ViewerFlags::None);
            static Reference<Controls::CanvasViewer> Create(
                  Controls::Control& parent,
                  string_view layout,
                  uint32 canvasWidth,
                  uint32 canvasHeight,
                  Controls::ViewerFlags flags = Controls::ViewerFlags::None);
            static Pointer<Controls::CanvasViewer> Create(
                  string_view layout,
                  uint32 canvasWidth,
                  uint32 canvasHeight,
                  Controls::ViewerFlags flags = ViewerFlags::None);
            static Reference<Controls::CanvasViewer> Create(
                  Controls::Control* parent,
                  const ConstString& caption,
                  string_view layout,
                  uint32 canvasWidth,
                  uint32 canvasHeight,
                  Controls::ViewerFlags flags = ViewerFlags::None);
            static Reference<Controls::CanvasViewer> Create(
                  Controls::Control& parent,
                  const ConstString& caption,
                  string_view layout,
                  uint32 canvasWidth,
                  uint32 canvasHeight,
                  Controls::ViewerFlags flags = ViewerFlags::None);
            static Pointer<Controls::CanvasViewer> Create(
                  const ConstString& caption,
                  string_view layout,
                  uint32 canvasWidth,
                  uint32 canvasHeight,
                  Controls::ViewerFlags flags = ViewerFlags::None);
        };
        class EXPORT ImageView
        {
            ImageView() = delete;

          public:
            static Pointer<Controls::ImageView> Create(
                  string_view layout, Controls::ViewerFlags flags = Controls::ViewerFlags::None);
            static Reference<Controls::ImageView> Create(
                  Controls::Control* parent,
                  string_view layout,
                  Controls::ViewerFlags flags = Controls::ViewerFlags::None);
            static Reference<Controls::ImageView> Create(
                  Controls::Control& parent,
                  string_view layout,
                  Controls::ViewerFlags flags = Controls::ViewerFlags::None);
            static Pointer<Controls::ImageView> Create(
                  const ConstString& caption,
                  string_view layout,
                  Controls::ViewerFlags flags = Controls::ViewerFlags::None);
            static Reference<Controls::ImageView> Create(
                  Controls::Control* parent,
                  const ConstString& caption,
                  string_view layout,
                  Controls::ViewerFlags flags = Controls::ViewerFlags::None);
            static Reference<Controls::ImageView> Create(
                  Controls::Control& parent,
                  const ConstString& caption,
                  string_view layout,
                  Controls::ViewerFlags flags = Controls::ViewerFlags::None);
        };
        class EXPORT ListView
        {
            ListView() = delete;

          public:
            static Pointer<Controls::ListView> Create(
                  string_view layout,
                  std::initializer_list<ConstString> columns,
                  Controls::ListViewFlags flags = Controls::ListViewFlags::None);
            static Reference<Controls::ListView> Create(
                  Controls::Control* parent,
                  string_view layout,
                  std::initializer_list<ConstString> columns,
                  Controls::ListViewFlags flags = Controls::ListViewFlags::None);
            static Reference<Controls::ListView> Create(
                  Controls::Control& parent,
                  string_view layout,
                  std::initializer_list<ConstString> columns,
                  Controls::ListViewFlags flags = Controls::ListViewFlags::None);
        };
        class EXPORT ComboBox
        {
            ComboBox() = delete;

          public:
            static Pointer<Controls::ComboBox> Create(
                  string_view layout, const ConstString& text = string_view(), char itemsSeparator = ',');

            static Reference<Controls::ComboBox> Create(
                  Controls::Control* parent,
                  string_view layout,
                  const ConstString& text = string_view(),
                  char itemsSeparator     = ',');
            static Reference<Controls::ComboBox> Create(
                  Controls::Control& parent,
                  string_view layout,
                  const ConstString& text = string_view(),
                  char itemsSeparator     = ',');
        };
        class EXPORT NumericSelector
        {
            NumericSelector() = delete;

          public:
            static Pointer<Controls::NumericSelector> Create(
                  const int64 minValue, const int64 maxValue, int64 value, string_view layout);
            static Reference<Controls::NumericSelector> Create(
                  Controls::Control* parent,
                  const int64 minValue,
                  const int64 maxValue,
                  int64 value,
                  string_view layout);
            static Reference<Controls::NumericSelector> Create(
                  Controls::Control& parent,
                  const int64 minValue,
                  const int64 maxValue,
                  int64 value,
                  string_view layout);
        };
        class EXPORT Window
        {
            Window() = delete;

          public:
            static Pointer<Controls::Window> Create(
                  const ConstString& caption,
                  string_view layout,
                  Controls::WindowFlags windowFlags = Controls::WindowFlags::None);
        };
        class EXPORT Desktop
        {
            Desktop() = delete;

          public:
            static Pointer<Controls::Desktop> Create();
        };
        class EXPORT TreeView
        {
            TreeView() = delete;

          public:
            static Pointer<Controls::TreeView> Create(
                  string_view layout,
                  std::initializer_list<ConstString> columns,
                  const Controls::TreeViewFlags flags = Controls::TreeViewFlags::None);
            static Reference<Controls::TreeView> Create(
                  Control* parent,
                  string_view layout,
                  std::initializer_list<ConstString> columns,
                  const Controls::TreeViewFlags flags = Controls::TreeViewFlags::None);
            static Reference<Controls::TreeView> Create(
                  Control& parent,
                  string_view layout,
                  std::initializer_list<ConstString> columns,
                  const Controls::TreeViewFlags flags = Controls::TreeViewFlags::None);
        };
        class EXPORT Grid
        {
            Grid() = delete;

          public:
            static Pointer<Controls::Grid> Create(
                  string_view layout, uint32 columnsNo, uint32 rowsNo, Controls::GridFlags flags);
            static Reference<Controls::Grid> Create(
                  Controls::Control* parent,
                  string_view layout,
                  uint32 columnsNo,
                  uint32 rowsNo,
                  Controls::GridFlags flags);
            static Reference<Controls::Grid> Create(
                  Controls::Control& parent,
                  string_view layout,
                  uint32 columnsNo,
                  uint32 rowsNo,
                  Controls::GridFlags flags);
        };
        class EXPORT PropertyList
        {
            PropertyList() = delete;

          public:
            static Pointer<Controls::PropertyList> Create(
                  string_view layout,
                  Reference<PropertiesInterface> object,
                  PropertyListFlags flags = PropertyListFlags::None);
            static Reference<Controls::PropertyList> Create(
                  Controls::Control* parent,
                  string_view layout,
                  Reference<PropertiesInterface> object,
                  PropertyListFlags flags = PropertyListFlags::None);
            static Reference<Controls::PropertyList> Create(
                  Controls::Control& parent,
                  string_view layout,
                  Reference<PropertiesInterface> object,
                  PropertyListFlags flags = PropertyListFlags::None);
        };
        class EXPORT KeySelector
        {
            KeySelector() = delete;

          public:
            static Reference<Controls::KeySelector> Create(
                  Controls::Control* parent,
                  string_view layout,
                  Input::Key keyCode     = Input::Key::None,
                  KeySelectorFlags flags = KeySelectorFlags::None);
            static Reference<Controls::KeySelector> Create(
                  Controls::Control& parent,
                  string_view layout,
                  Input::Key keyCode     = Input::Key::None,
                  KeySelectorFlags flags = KeySelectorFlags::None);
            static Pointer<Controls::KeySelector> Create(
                  string_view layout,
                  Input::Key keyCode     = Input::Key::None,
                  KeySelectorFlags flags = KeySelectorFlags::None);
        };
        class EXPORT ColorPicker
        {
            ColorPicker() = delete;

          public:
            static Reference<Controls::ColorPicker> Create(
                  Controls::Control* parent, string_view layout, Graphics::Color color);
            static Reference<Controls::ColorPicker> Create(
                  Controls::Control& parent, string_view layout, Graphics::Color color);
            static Pointer<Controls::ColorPicker> Create(string_view layout, Graphics::Color color);
        };
        class EXPORT CharacterTable
        {
            CharacterTable() = delete;

          public:
            static Reference<Controls::CharacterTable> Create(Controls::Control* parent, string_view layout);
            static Reference<Controls::CharacterTable> Create(Controls::Control& parent, string_view layout);
            static Pointer<Controls::CharacterTable> Create(string_view layout);
        };
    } // namespace Factory

}; // namespace Controls

namespace Log
{
    enum class Severity : uint32
    {
        Fatal         = 4,
        InternalError = 3,
        Error         = 2,
        Warning       = 1,
        Information   = 0,
    };
    struct Message
    {
        Severity Type;
        const char* Content;
        const char* FileName;
        const char* Function;
        const char* Condition;
        uint32 LineNumber;
    };
    void EXPORT Report(
          Severity type,
          const char* fileName,
          const char* function,
          const char* condition,
          uint32 line,
          const char* format,
          ...);
    void EXPORT SetLogCallback(void (*callback)(const Message&));
    bool EXPORT ToFile(const std::filesystem::path& fileName);
    bool EXPORT ToOutputDebugString();
    bool EXPORT ToStdErr();
    bool EXPORT ToStdOut();
} // namespace Log

namespace Dialogs
{
    struct OnThemePreviewWindowDrawInterface;
}

namespace Application
{
    /// Options of Application::Init (they can be combined with `|`).
    enum class InitializationFlags : uint32
    {
        None = 0,

        CommandBar              = 0x0001, ///< a command bar (shortcut keys) is shown on the last line
        Menu                    = 0x0002, ///< a menu bar is shown on the first line (see Application::AddMenu)
        Maximized               = 0x0004, ///< the terminal window is maximized (frontend dependent)
        Fullscreen              = 0x0008, ///< the terminal window is full screen (frontend dependent)
        FixedSize               = 0x0010, ///< the terminal window can not be resized (frontend dependent)
        LoadSettingsFile        = 0x0020, ///< loads `<executable>.ini`; its [AppCUI] section configures the application
        AutoHotKeyForWindow     = 0x0040, ///< every new window receives a free Alt+1 .. Alt+9 hot key
        EnableFPSMode           = 0x0080, ///< Control::OnFrameUpdate is called ~30 times per second
        SingleWindowApp         = 0x0100, ///< single application mode: start with Application::RunSingleApp
        DisableAutoCloseDesktop = 0x0200, ///< the application keeps running after its last window was closed
    };

    /// Size of a character (SDL and Windows console frontends).
    enum class CharacterSize : uint32
    {
        Default = 0,
        Tiny,
        Small,
        Normal,
        Large,
        Huge
    };
    /// The frontend (terminal implementation) that displays the application.
    enum class FrontendType : uint32
    {
        Default        = 0,
        SDL            = 1,
        Terminal       = 2,
        WindowsConsole = 3,
        Tests          = 4,
        Custom         = 5, // implemented by the application (see CustomFrontendInterface)
        Browser        = 6, ///< HTML5 canvas inside a web page (wasm32-emscripten builds only)
    };
    /// Built-in color themes (defined in code: they need no file and work on every frontend). New themes are only
    /// appended, so the value of an existing theme never changes. See EnumerateThemes / GetThemeName.
    enum class ThemeType : uint32
    {
        Default      = 0,
        Dark         = 1,
        Light        = 2,
        HighContrast = 3, ///< accessibility: strong foreground / background separation
        Midnight     = 4, ///< dark blue / black
        Ocean        = 5, ///< teal / cyan
        Forest       = 6, ///< green / olive
        RetroGreen   = 7, ///< green on black (monochrome terminal)
        Amethyst     = 8, ///< dark purple: black windows in purple surroundings, made for reading code for hours
    };
    /// Where a theme listed by Application::EnumerateThemes comes from.
    enum class ThemeSource : uint32
    {
        BuiltIn  = 0, ///< one of the ThemeType themes
        File     = 1, ///< a `<Name>.theme` file from the themes folder
        Settings = 2, ///< an `[AppCUI.Theme.<Name>]` section of the settings file (edited themes, browser frontend)
    };
    /// A theme known to the theme registry (see Application::EnumerateThemes).
    struct ThemeInfo
    {
        std::string Name;        ///< the value of `[AppCUI] Theme=` (built-ins: e.g. "HighContrast")
        std::string DisplayName; ///< the name shown to the user (built-ins: e.g. "High Contrast")
        ThemeSource Source;      ///< built-in, `.theme` file or settings section
        ThemeType Type;          ///< the built-in theme (for a file or a settings section: its base, ThemeType::Default)
    };
    /// Characters used to draw lines, borders, arrows and other special characters.
    enum class SpecialCharacterSetType : uint32
    {
        Auto          = 0,
        Unicode       = 1,
        LinuxTerminal = 2,
        Ascii         = 3
    };

    /// Type of a FrontendEvent produced by a CustomFrontendInterface.
    enum class FrontendEventType : uint32
    {
        None = 0,
        KeyPressed,        // Key (code + modifiers) and UnicodeChar
        ShiftStateChanged, // Key holds the new modifiers (Alt / Ctrl / Shift)
        MouseDown,         // X, Y, Button, Key (modifiers)
        MouseUp,           // X, Y, Button, Key (modifiers)
        MouseMove,         // X, Y, Button (buttons still pressed), Key (modifiers)
        MouseWheel,        // X, Y, Wheel, Key (modifiers)
        Resized,           // Width, Height
        Closed,            // the application should close
        RedrawRequested,   // repaint everything (and flush the whole screen again)
    };
    /// An input event produced by a custom frontend (see CustomFrontendInterface::WaitForEvent).
    struct FrontendEvent
    {
        FrontendEventType Type    = FrontendEventType::None;
        Input::Key Key            = Input::Key::None;
        char16 UnicodeChar        = 0;
        int32 X                   = 0;
        int32 Y                   = 0;
        Input::MouseButton Button = Input::MouseButton::None;
        Input::MouseWheel Wheel   = Input::MouseWheel::None;
        uint32 Width              = 0;
        uint32 Height             = 0;
    };

    /// A frontend implemented by the application instead of a real terminal (headless / remote / recording screens).
    /// Select it with InitializationData::Frontend = FrontendType::Custom and InitializationData::CustomFrontend.
    /// AppCUI calls every method from the UI thread; the object is NOT owned by AppCUI and must outlive the application.
    /// The clipboard of a custom frontend is private to the process (it never reaches the OS clipboard).
    class CustomFrontendInterface
    {
      public:
        virtual ~CustomFrontendInterface() = default;

        /// `width` / `height` hold the requested size (InitializationData::Width/Height, may be 0); both must be > 0
        /// on return.
        virtual bool OnInit(uint32& width, uint32& height) = 0;
        /// Called once when the application stops; the frontend receives no other call afterwards.
        virtual void OnUnInit() = 0;
        /// The entire screen: `width * height` characters, row major (valid only during the call).
        virtual void OnFlushToScreen(const Graphics::Character* characters, uint32 width, uint32 height) = 0;
        /// New position / visibility of the text cursor.
        virtual void OnUpdateCursor(uint32 x, uint32 y, bool visible) = 0;
        /// Waits at most `timeoutMs` milliseconds for the next event; returns false on timeout.
        virtual bool WaitForEvent(FrontendEvent& evnt, uint32 timeoutMs) = 0;
        /// Whether a special character set can be displayed (queried when the set is SpecialCharacterSetType::Auto).
        virtual bool HasSupportFor(SpecialCharacterSetType type)
        {
            return type != SpecialCharacterSetType::Auto;
        }
    };

    /// Every parameter of Application::Init. Values read from the settings file (InitializationFlags::LoadSettingsFile)
    /// override the corresponding fields.
    struct InitializationData
    {
        uint32 Width;                                     ///< width in characters (0 = frontend default)
        uint32 Height;                                    ///< height in characters (0 = frontend default)
        FrontendType Frontend;                            ///< frontend used to display the application
        CharacterSize CharSize;                           ///< character size (SDL / Windows console)
        InitializationFlags Flags;                        ///< initialization options
        string_view FontName;                             ///< font name (Windows console)
        Utils::FixSizeString<32> ThemeName;               ///< name of a `.theme` file (from ThemeFolder) to load
        Utils::String ThemeFolder;                        ///< folder with `.theme` files (relative to the executable)
        ThemeType Theme;                                  ///< built-in theme (also the base of a loaded `.theme`)
        SpecialCharacterSetType SpecialCharacterSet;      ///< characters used to draw lines and borders
        Controls::Desktop* (*CustomDesktopConstructor)(); ///< creates a custom desktop (nullptr = default desktop)
        CustomFrontendInterface* CustomFrontend;          ///< required (and only used) when Frontend is FrontendType::Custom

        InitializationData()
            : Width(0), Height(0), Frontend(FrontendType::Default), CharSize(CharacterSize::Default),
              Flags(InitializationFlags::None), FontName(""), ThemeFolder("Themes"), Theme(ThemeType::Default),
              SpecialCharacterSet(SpecialCharacterSetType::Auto), CustomDesktopConstructor(nullptr),
              CustomFrontend(nullptr)
        {
        }
    };

    /// How Application::ArrangeWindows places the desktop windows.
    enum class ArrangeWindowsMethod
    {
        MaximizedAll,
        Cascade,
        Vertical,
        Horizontal,
        Grid
    };

    class EXPORT CommandBar
    {
        void* Controller;

      public:
        CommandBar();
        void Init(void* controller);
        bool SetCommand(Input::Key keyCode, const ConstString& caption, int CommandID);
        /// Uses binding.Key / binding.Caption; an unassigned binding (Key::None) is skipped
        bool SetCommand(const Input::KeyBinding& binding, int CommandID);
    };

    struct Config
    {
        using CustomColorNameStorage = std::map<std::string, Graphics::CustomColor>;
        struct CategoryColorsData
        {
            CustomColorNameStorage data;
            Dialogs::OnThemePreviewWindowDrawInterface* previewInterface;
        };
        using CustomColorStorage = std::map<std::string, CategoryColorsData>;

        Graphics::ObjectColorState SearchBar, Border, Lines, Editor, LineMarker;

        struct
        {
            Graphics::ObjectColorState Text, HotKey;
            Graphics::ColorPair ShadowColor;
        } Button;
        struct
        {
            Graphics::ColorPair Normal, HotKey, Inactive, Error, Warning, Hovered, Focused, Highlighted, Emphasized1,
                  Emphasized2, Emphasized3;
        } Text;
        struct
        {
            Graphics::ColorPair Inactive, Hovered, Pressed, Checked, Unchecked, Unknown, Desktop, Arrows, Close,
                  Maximized, Resize;
        } Symbol;
        struct
        {
            Graphics::ColorPair Normal, Inactive, OverInactiveItem, OverSelection;
        } Cursor;
        struct
        {
            Graphics::ColorPair Editor, LineMarker, Text, SearchMarker, SimilarText;
        } Selection;
        struct
        {
            Graphics::ColorPair Empty, Full;
        } ProgressStatus;
        struct
        {
            Graphics::ObjectColorState Text, HotKey, ShortCut, Symbol;
        } Menu, ParentMenu;
        struct
        {
            Graphics::ObjectColorState Text, HotKey, Symbol;
        } Header;
        struct
        {
            Graphics::ObjectColorState Bar, Arrows, Position;
        } ScrollBar;
        struct
        {
            Graphics::ColorPair Text, Arrow;
        } ToolTip;
        struct
        {
            Graphics::ObjectColorState Text, HotKey, ListText, ListHotKey;
        } Tab;
        struct
        {
            struct
            {
                Graphics::Color Normal, Inactive, Error, Warning, Info;
            } Background;
        } Window;

        std::filesystem::path ThemesFolder;
        ThemeType Theme;
        CustomColorStorage CustomColors;

        bool SerializeCustomColors(AppCUI::Utils::LocalString<8192> &bufferToSerializeTo);
        bool DeserializeCustomColors(Utils::IniObject& configFile);
    };

    /// Colors of the current theme (nullptr if the application is not initialized).
    EXPORT Config* GetAppConfig();
    /// Settings read from `<executable>.ini` (InitializationFlags::LoadSettingsFile); nullptr if the application is
    /// not initialized.
    EXPORT Utils::IniObject* GetAppSettings();
    /// Writes the settings (GetAppSettings) back to GetAppSettingsFile().
    EXPORT bool SaveAppSettings();
    /// Adds the default [AppCUI] keys that are missing from `ini` (rewrites all of them when clearExistingSettings is
    /// true).
    EXPORT void UpdateAppCUISettings(Utils::IniObject& ini, bool clearExistingSettings = false);
    /// Same as above, applied to the settings of the running application.
    EXPORT bool UpdateAppCUISettings(bool clearExistingSettings = false);
    /// Path of the settings file: the path of the executable with the `.ini` extension.
    EXPORT std::filesystem::path GetAppSettingsFile();

    /// Keyboard modifier profile ([AppCUI] Keyboard.Ctrl / Keyboard.Alt).
    EXPORT const Input::ModifierMap& GetModifierMap();
    /// Applies a keyboard modifier profile immediately and updates the in-memory settings (call SaveAppSettings to
    /// persist it).
    EXPORT void SetModifierMap(const Input::ModifierMap& map);

    /// Initializes AppCUI with the default parameters and the given flags. Returns false on failure.
    NODISCARD("Check the return of the Init function. If false, AppCUI has not been initialized properly")
    EXPORT bool Init(Application::InitializationFlags flags = Application::InitializationFlags::None);

    /// Initializes AppCUI with the parameters described by `initData` (the settings file, if loaded, may change them).
    NODISCARD("Check the return of the Init function. If false, AppCUI has not been initialized properly")
    EXPORT bool Init(InitializationData& initData);

    /// Initializes AppCUI on the in-memory test frontend (FrontendType::Tests); see RunTestScript.
    NODISCARD("Check the return of the InitForTests function. If false, AppCUI has not been initialized properly")
    EXPORT bool InitForTests(
          uint32 width,
          uint32 height,
          Application::InitializationFlags flags = Application::InitializationFlags::None,
          bool asciiMode                         = false);

    /// Runs the event loop until Close() is called (or, by default, until the last window is closed), then
    /// un-initializes AppCUI.
    EXPORT bool Run();
    /// Runs a test script (key presses, mouse events, screen hash checks) on an application started with
    /// InitForTests. Returns false if a check of the script failed.
    EXPORT bool RunTestScript(std::string_view script);
    /// Runs an application initialized with InitializationFlags::SingleWindowApp: `singleApp` replaces the desktop.
    EXPORT bool RunSingleApp(unique_ptr<Controls::SingleApp> singleApp);
    /// Adds a top level window to the desktop. `referal` is the window that opened it (the windows manager shows the
    /// windows as a tree) and the last parameter describes how it was created. Returns the handle of the new window.
    EXPORT Controls::ItemHandle AddWindow(
          unique_ptr<Controls::Window> wnd,
          Controls::ItemHandle referal = Controls::InvalidItemHandle,
          const ConstString&  = "");
    /// Adds a top level window opened from `referalWindow`.
    EXPORT Controls::ItemHandle AddWindow(
          unique_ptr<Controls::Window> wnd, Controls::Window* referalWindow, const ConstString& = "");
    /// Adds a top level window opened from `referalWindow`.
    EXPORT Controls::ItemHandle AddWindow(
          unique_ptr<Controls::Window> wnd,
          Utils::Reference<Controls::Window> referalWindow, const ConstString& = "");
    /// Adds a menu to the menu bar (requires InitializationFlags::Menu). Returns nullptr on failure.
    EXPORT Controls::Menu* AddMenu(const ConstString& name);
    /// Size of the whole application (terminal) in characters.
    EXPORT bool GetApplicationSize(Graphics::Size& size);
    /// Size of the desktop client area (without the menu bar and the command bar).
    EXPORT bool GetDesktopSize(Graphics::Size& size);
    /// The focused desktop window (or nullptr).
    EXPORT Utils::Reference<Controls::Window> GetCurrentWindow();
    /// Re-arranges every desktop window.
    EXPORT void ArrangeWindows(ArrangeWindowsMethod method);
    /// Sends an event to `control` as if `sourceControl` had raised it (only valid after Init).
    EXPORT void RaiseEvent(
          Utils::Reference<Controls::Control> control,
          Utils::Reference<Controls::Control> sourceControl,
          Controls::Event eventType,
          int controlID);
    /// The desktop (only valid after Init).
    EXPORT Utils::Reference<Controls::Desktop> GetDesktop();
    /// Stops the event loop (the application closes).
    EXPORT void Close();
    /// Switches to a built-in theme. The colors registered with Dialogs::ThemeEditor::RegisterCustomColors return to
    /// their registered values and every Dialogs::OnThemeChangedInterface listener is notified.
    EXPORT void SetTheme(ThemeType themeType);
    /// Switches to a theme by name: a built-in theme (see GetThemeType; a `<Name>.theme` file of the themes folder, if
    /// any, is applied over it), else an `[AppCUI.Theme.NAME]` section of the settings file (NAME = themeName), else
    /// `<name>.theme` from the themes folder (applied over ThemeType::Default). Listeners are notified. Returns false (and keeps the
    /// current theme) if the theme can not be found or loaded.
    EXPORT bool SetTheme(std::string_view themeName);
    /// Name of the current theme (see ThemeInfo::Name); empty if the colors were edited in the theme editor and not
    /// saved under a name.
    EXPORT std::string GetCurrentThemeName();

    /// Theme registry: the canonical name of a built-in theme (e.g. "HighContrast"); empty for an invalid value.
    EXPORT std::string_view GetThemeName(ThemeType themeType);
    /// Theme registry: the name of a built-in theme shown to the user (e.g. "High Contrast").
    EXPORT std::string_view GetThemeDisplayName(ThemeType themeType);
    /// Theme registry: the built-in theme called `themeName`. Case-insensitive; spaces, '-' and '_' are ignored (so
    /// "High Contrast", "high-contrast" and "HIGHCONTRAST" all match). std::nullopt if `themeName` is not built-in.
    EXPORT std::optional<ThemeType> GetThemeType(std::string_view themeName);
    /// Theme registry: true if `themeName` names a built-in theme (see GetThemeType).
    EXPORT bool IsBuiltInTheme(std::string_view themeName);
    /// Theme registry: every built-in theme (in ThemeType order), then the `[AppCUI.Theme.NAME]` sections of the
    /// settings file, then the `*.theme` files of the themes folder. A name is listed once (case-insensitive; the first
    /// source wins, the way SetTheme resolves it). Without an initialized application, only the built-in themes are
    /// listed.
    EXPORT std::vector<ThemeInfo> EnumerateThemes();
    /// Writes `[AppCUI] Theme=<themeName>` to the settings (GetAppSettings) and saves them to GetAppSettingsFile(), so
    /// that the next start uses this theme (with InitializationFlags::LoadSettingsFile). Built-in names are written in
    /// their canonical form. Returns false if the name is empty or the settings could not be saved.
    EXPORT bool SaveThemeToSettings(std::string_view themeName);
    /// True if the application uses a settings file (InitializationFlags::LoadSettingsFile): the theme dialogs only
    /// offer to keep a theme after a restart in that case.
    EXPORT bool UsesSettingsFile();
    /// Changes the characters used to draw lines, borders and other special characters.
    EXPORT bool SetSpecialCharacterSet(SpecialCharacterSetType characterSetType);
    /// AppCUI settings exposed as properties (for a PropertyList).
    EXPORT Utils::PropertiesInterface* GetAppPropertiesObject();
}; // namespace Application

namespace Dialogs
{
    class EXPORT MessageBox
    {
        MessageBox() = delete;

      public:
        static void ShowError(const ConstString& title, const ConstString& message);
        static void ShowNotification(const ConstString& title, const ConstString& message);
        static void ShowWarning(const ConstString& title, const ConstString& message);
        static Result ShowOkCancel(const ConstString& title, const ConstString& message);
        static Result ShowYesNoCancel(const ConstString& title, const ConstString& message);
        /// Returns Result::Yes or Result::No (closing the window / Esc means No).
        static Result ShowYesNo(const ConstString& title, const ConstString& message);
    };

    /// Modal open / save file dialogs.
    ///
    /// `extensionsFilter` restricts the files that are shown. If it is empty, "All files" is used. Format:
    /// `<Name>:ext|<Name>:ext|...` or `<Name>:ext1,ext2,ext3|<Name>:ext|...`. For example
    /// `"Text Files:txt|Images:jpg,jpeg,png|Documents:pdf,doc,docx,xlsx,xls,ppt,pptx"` shows the "Text Files" filter
    /// (only `.txt` files); if the user selects "Images", `.jpg`, `.jpeg` and `.png` files are shown.
    class EXPORT FileDialog
    {
        FileDialog() = delete;

      public:
        static optional<std::filesystem::path> ShowSaveFileWindow(
              const ConstString& fileName, const ConstString& extensionsFilter, const std::filesystem::path& path);
        static optional<std::filesystem::path> ShowOpenFileWindow(
              const ConstString& fileName, const ConstString& extensionsFilter, const std::filesystem::path& path);
    };

    class EXPORT WindowManager
    {
        WindowManager() = delete;

      public:
        static void Show();
    };

    struct OnThemeChangedInterface
    {
        virtual ~OnThemeChangedInterface() = default;
        virtual void OnThemeChanged(const Application::Config& config) = 0;
    };

    struct OnThemePreviewWindowDrawInterface
    {
        virtual ~OnThemePreviewWindowDrawInterface() = default;
        virtual void OnPreviewWindowDraw(
              std::string_view categoryName,
              Graphics::Renderer& r,
              int startingX,
              int startingY,
              Graphics::Size sz,
              const Application::Config::CustomColorNameStorage& colors) = 0;
    };

    class EXPORT ThemeEditor
    {
        ThemeEditor() = delete;

      public:
        static void Show();
        /// Adds a color category of the application (shown by the theme editor, saved in .theme files). `colors` are
        /// the values every theme switch gives back (built-in themes do not define custom colors), unless
        /// RegisterCustomColorsForTheme gave other values for the new theme; a theme file or settings section that
        /// holds some of them wins.
        static bool RegisterCustomColors(
              std::string category_name,
              Application::Config::CustomColorNameStorage colors,
              OnThemePreviewWindowDrawInterface* previewInterface);
        /// Values of some colors of a registered category for one built-in theme (for example darker text colors for
        /// ThemeType::Light, whose windows are light): switching to `theme` gives them back instead of the values of
        /// RegisterCustomColors; a `<Name>.theme` file of that theme still wins. Every name must be registered. If
        /// `theme` is the current (not edited) theme, it is built again at once, as a switch to it would build it, and
        /// the theme listeners are notified when a color changed. Returns false for an unknown category or name.
        static bool RegisterCustomColorsForTheme(
              std::string_view category_name,
              Application::ThemeType theme,
              Application::Config::CustomColorNameStorage colors);
        static void RemovePreviewDrawListener(OnThemePreviewWindowDrawInterface* previewInterface);
        static bool RegisterOnThemeChangeCallback(OnThemeChangedInterface* listener);
        static void RemoveOnThemeChangeCallback(OnThemeChangedInterface* listener);
    };

    /// Lets the user pick a theme from Application::EnumerateThemes (built-in themes first, then `.theme` files and
    /// themes stored in the settings file). Moving through the list previews the theme on the whole application; Enter
    /// / "Apply" keeps it, Esc / "Cancel" restores the theme that was active when the dialog opened. "Edit..." opens
    /// the theme editor on the selected theme. When the application uses a settings file, Apply asks whether the theme
    /// should be kept after a restart (Application::SaveThemeToSettings).
    class EXPORT ThemePicker
    {
        ThemePicker() = delete;

      public:
        /// Returns true if a theme was applied (Apply, or Apply in the theme editor), false if the dialog was cancelled.
        static bool Show();
    };
} // namespace Dialogs

namespace Endian
{

#ifdef _MSC_VER
// if it's msvc, we assume little endian
#    define GVIEW_LITTLE_ENDIAN
#elif defined(__BYTE_ORDER__)
// GCC and Clang name the byte-order constants __ORDER_*_ENDIAN__ (__LITTLE_ENDIAN__ is undefined on GCC and is 1 on Clang)
#    if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#        define GVIEW_LITTLE_ENDIAN
#    else
#        define GVIEW_BIG_ENDIAN
#    endif
#else
#    error "Unknown endianness"
#endif

    inline uint8_t Swap(uint8_t x)
    {
        return x;
    }

    inline uint16_t Swap(uint16_t x)
    {
#ifdef _MSC_VER
        return _byteswap_ushort(x);
#else
        return __builtin_bswap16(x);
#endif
    }

    inline uint32_t Swap(uint32_t x)
    {
#ifdef _MSC_VER
        return _byteswap_ulong(x);
#else
        return __builtin_bswap32(x);
#endif
    }

    inline uint64_t Swap(uint64_t x)
    {
#ifdef _MSC_VER
        return _byteswap_uint64(x);
#else
        return __builtin_bswap64(x);
#endif
    }

#define SWAP_SIGNED(fn, t)                                                                                             \
    inline int##t##_t fn(int##t##_t x)                                                                                 \
    {                                                                                                                  \
        return fn(static_cast<uint##t##_t>(x));                                                                        \
    }
    SWAP_SIGNED(Swap, 8);
    SWAP_SIGNED(Swap, 16);
    SWAP_SIGNED(Swap, 32);
    SWAP_SIGNED(Swap, 64);

    inline uint8_t NativeToBig(uint8_t x)
    {
        return x;
    }

    inline uint16_t NativeToBig(uint16_t x)
    {
#ifdef GVIEW_LITTLE_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    inline uint32_t NativeToBig(uint32_t x)
    {
#ifdef GVIEW_LITTLE_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    inline uint64_t NativeToBig(uint64_t x)
    {
#ifdef GVIEW_LITTLE_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    SWAP_SIGNED(NativeToBig, 8);
    SWAP_SIGNED(NativeToBig, 16);
    SWAP_SIGNED(NativeToBig, 32);
    SWAP_SIGNED(NativeToBig, 64);

    inline uint8_t BigToNative(uint8_t x)
    {
        return x;
    }

    inline uint16_t BigToNative(uint16_t x)
    {
#ifdef GVIEW_LITTLE_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    inline uint32_t BigToNative(uint32_t x)
    {
#ifdef GVIEW_LITTLE_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    inline uint64_t BigToNative(uint64_t x)
    {
#ifdef GVIEW_LITTLE_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    SWAP_SIGNED(BigToNative, 8);
    SWAP_SIGNED(BigToNative, 16);
    SWAP_SIGNED(BigToNative, 32);
    SWAP_SIGNED(BigToNative, 64);

    inline uint8_t LittleToNative(uint8_t x)
    {
        return x;
    }

    inline uint16_t LittleToNative(uint16_t x)
    {
#ifdef GVIEW_BIG_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    inline uint32_t LittleToNative(uint32_t x)
    {
#ifdef GVIEW_BIG_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    inline uint64_t LittleToNative(uint64_t x)
    {
#ifdef GVIEW_BIG_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    SWAP_SIGNED(LittleToNative, 8);
    SWAP_SIGNED(LittleToNative, 16);
    SWAP_SIGNED(LittleToNative, 32);
    SWAP_SIGNED(LittleToNative, 64);

    inline uint8_t NativeToLittle(uint8_t x)
    {
        return x;
    }

    inline uint16_t NativeToLittle(uint16_t x)
    {
#ifdef GVIEW_BIG_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    inline uint32_t NativeToLittle(uint32_t x)
    {
#ifdef GVIEW_BIG_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    inline uint64_t NativeToLittle(uint64_t x)
    {
#ifdef GVIEW_BIG_ENDIAN
        return Swap(x);
#else
        return x;
#endif
    }

    SWAP_SIGNED(NativeToLittle, 8);
    SWAP_SIGNED(NativeToLittle, 16);
    SWAP_SIGNED(NativeToLittle, 32);
    SWAP_SIGNED(NativeToLittle, 64);

#undef SWAP_SIGNED

} // namespace Endian
} // namespace AppCUI

// inline operations for enum classes
ADD_FLAG_OPERATORS(AppCUI::Application::InitializationFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Input::Key, AppCUI::uint32);
ADD_FLAG_OPERATORS(AppCUI::Input::MouseButton, AppCUI::uint32);
ADD_FLAG_OPERATORS(AppCUI::Graphics::WriteTextFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Graphics::TextAlignament, AppCUI::uint32);
ADD_FLAG_OPERATORS(AppCUI::Graphics::ProgressStatus::Flags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::ColumnsHeaderViewFlags, AppCUI::uint32);
ADD_FLAG_OPERATORS(AppCUI::Controls::CopyClipboardFlags, AppCUI::uint32);
ADD_FLAG_OPERATORS(AppCUI::Controls::TextAreaFlags, AppCUI::uint32);
ADD_FLAG_OPERATORS(AppCUI::Controls::ListViewFlags, AppCUI::uint32);
ADD_FLAG_OPERATORS(AppCUI::Controls::TabFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::WindowFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::ButtonFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::TextFieldFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::SplitterFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::ViewerFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Utils::NumberParseFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Utils::NumericFormatFlags, AppCUI::uint16)
ADD_FLAG_OPERATORS(AppCUI::Controls::TreeViewFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::GridFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::PropertyListFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::KeySelectorFlags, AppCUI::uint32)
ADD_FLAG_OPERATORS(AppCUI::Controls::UserControlFlags, AppCUI::uint32)
