#include <assert.h>
#include <stdarg.h>
#include <time.h>
#include <iostream>

#include "strings/str_split.h"
#include "strings/strip.h"
#include "strings/str_format.h"
#include "date/dt_format.h"

using namespace sparrow;
void test_str_split() {
    // auto r = StrSplit("- This, a sample string.", " ,.-");
    auto r = StrSplit("- This, a sample string.", [](char c) -> bool {
        if (c == ' ' || c == ',' || c == '.' || c == '-') {
            return true;
        }
        return false;
    });

    for (const auto &item : r) {
        std::cout << "[" << item << "]" << std::endl;
    }
}

void test_strip() {
    auto r = StripPrefix("HelloWorld", "Hello");
    std::cout << "StripPrefix:[" << r << "]" << std::endl;
    auto e = StripSuffix("HelloWorld", "World");
    std::cout << "StripSuffix:[" << e << "]" << std::endl;

    std::string s("   AbdcDEF ");
    std::string ss = StringTrim(s);
    std::cout << "StringTrim:[" << ss << "]" << std::endl;
    StrTrim(s);
    std::cout << "StrTrim:[" << s << "]" << std::endl;
    std::cout << "ToUpper:[" << ToUpper(ss) << "]" << std::endl;
    std::cout << "ToLower:[" << ToLower(ss) << "]" << std::endl;
}

void test_format() {
    auto s   = "Austin";
    int age  = 10;
    auto str = Asprintf("My name is %s, i am %d years old", s, age);
    std::cout << "Asprintf:[" << str << "]" << std::endl;

    std::string f = Format("{} world{} {}", "Hello", '!', 123);
    assert(f == "Hello world! 123");
    assert(Format("abc:{   {  !", "Hello", '!', 123) == "abc:{   {  !");
    assert(Format("abc:{   {}  !", "Hello", '!', 123) == "abc:{   Hello  !");

    std::cout << "format:[" << f << "]" << std::endl;
}

void test_date_time() {
    std::cout << DateTimeString() << std::endl;
    std::cout << FixTimeStampString() << std::endl;
    std::cout << UTCTimeString() << std::endl;
    std::cout << DateTimeFriendlyString() << std::endl;
    std::cout << ShortDateString() << std::endl;
    std::cout << ShortDateString2() << std::endl;
    std::cout << ShortTimeString() << std::endl;
    std::cout << ShortTimeString2() << std::endl;
}

int main() {
    test_str_split();
    test_strip();
    test_format();
    test_date_time();
    return 0;
}
