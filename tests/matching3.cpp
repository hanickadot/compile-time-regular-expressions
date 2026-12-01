#include <ctre-unicode.hpp>
#include <string_view>

void empty_symbol() { }

using namespace ctre::literals;
using namespace ctre::test_literals;
using namespace std::string_view_literals;

#if CTRE_CNTTP_COMPILER_CHECK

#define TEST_MATCH(id, pattern, subject) static_assert(ctre::match<pattern>(subject))

#define TEST_SEARCH(id, pattern, subject) static_assert(ctre::search<pattern>(subject))

#define TEST_NOT_MATCH(id, pattern, subject) static_assert(!ctre::match<pattern>(subject))

#define TEST_NOT_SEARCH(id, pattern, subject) static_assert(!ctre::search<pattern>(subject))

#else

#define TEST_MATCH(id, pattern, subject) static constexpr inline auto _ptn ## id = ctll::fixed_string(pattern); static_assert(ctre::re<_ptn ## id>().match(subject))

#define TEST_SEARCH(id, pattern, subject) static constexpr inline auto _ptn ## id = ctll::fixed_string(pattern); static_assert(ctre::re<_ptn ## id>().search(subject))

#define TEST_NOT_MATCH(id, pattern, subject) static constexpr inline auto _ptn ## id = ctll::fixed_string(pattern); static_assert(!ctre::re<_ptn ## id>().match(subject))

#define TEST_NOT_SEARCH(id, pattern, subject) static constexpr inline auto _ptn ## id = ctll::fixed_string(pattern); static_assert(!ctre::re<_ptn ## id>().search(subject))
#endif

TEST_MATCH(1, "blabla","blabla");
TEST_NOT_MATCH(2,"blabla","blabla2");

TEST_SEARCH(3, "", "abc");
TEST_MATCH(4, "abc", "abc");

TEST_MATCH(5, "a", "a");
TEST_SEARCH(6, "a", "abc");
TEST_SEARCH(7, "b", "abc");
TEST_NOT_MATCH(8, "^b", "abc");
TEST_NOT_MATCH(9, "b", "a");
TEST_MATCH(10, ".", "a");
TEST_SEARCH(11, ".", "abc");
TEST_MATCH(12, "[\\-]", "-");
TEST_MATCH(13, "[\\\\]", "\\");
TEST_MATCH(14, "[a-z]", "a");
TEST_MATCH(15, "[a-z]", "f");
TEST_MATCH(16, "[a-z]", "z");
TEST_NOT_MATCH(17, "[a-z]", "Z");
TEST_MATCH(18, "^[\\x30-\\x39]+?$", "123456789");
TEST_MATCH(19, "[a-z0-9]", "0");
TEST_NOT_MATCH(20, "[a-z0-9]", "A");
TEST_MATCH(21, "[[:xdigit:]]", "0");
TEST_MATCH(22, "[[:xdigit:]]", "9");
TEST_MATCH(22b, "[[:xdigit:]]", "a");
TEST_MATCH(23, "[[:xdigit:]]", "A");
TEST_MATCH(24, "[[:xdigit:]]", "f");
TEST_NOT_MATCH(25, "[[:xdigit:]]", "g");
TEST_MATCH(26, "abcdef", "abcdef");
TEST_NOT_MATCH(27, "abcdef", "abcGef");
TEST_MATCH(28, "", "");
TEST_MATCH(29, "(?:a|b|c)", "a");
TEST_MATCH(30, "(?:a|b|c)", "b");
TEST_MATCH(31, "(?:a|b|c)", "c");
TEST_NOT_MATCH(32, "(?:a|b|c)", "d");
TEST_MATCH(33, "(?:xy)?", "xy");
TEST_MATCH(34, "(?:xy)?", "");
TEST_SEARCH(35, "(?:xy)?", "zxy");
TEST_SEARCH(36, "(?:xy)?$", "zxy");
TEST_NOT_MATCH(37, "~(?:xy)?$", "zxy");

TEST_MATCH(38, "^abc", "abc");
TEST_MATCH(39, "^def$", "def");
TEST_NOT_MATCH(40, "a^", "a");
TEST_NOT_MATCH(41, "$a", "a");

TEST_SEARCH(42, "a+?", "aaax");
TEST_SEARCH(43, "a+?", "ax");
TEST_NOT_MATCH(44, "a+?", "x");

TEST_SEARCH(45, "a++", "aaax");
TEST_SEARCH(46, "a++", "ax");
TEST_NOT_MATCH(47, "a++", "x");

TEST_MATCH(48, "a*?x", "aaax");
TEST_MATCH(49, "a*?x", "ax");
TEST_MATCH(50, "a*?x", "x");
TEST_NOT_MATCH(51, "a*?x", "y");

TEST_MATCH(52, "a*+x", "aaax");
TEST_MATCH(53, "a*+x", "ax");
TEST_MATCH(54, "a*+x", "x");
TEST_NOT_MATCH(55, "a*+x", "y");

TEST_NOT_MATCH(56, "a*+ab", "aaab");
TEST_NOT_MATCH(57, "a++ab", "aaab");
TEST_NOT_MATCH(58, "a*+ab", "ab");
TEST_NOT_MATCH(59, "a++ab", "aab");

TEST_MATCH(60, "a*+ba", "aaba");
TEST_MATCH(61, "a++ba", "aaba");
TEST_MATCH(62, "a*+ba", "ba");
TEST_MATCH(63, "a++ba", "aba");

TEST_MATCH(64, "a{3,}x", "aaax");
TEST_MATCH(65, "a{3,}x", "aaaax");

TEST_MATCH(66, "^a{5}", "aaaaa");
TEST_SEARCH(67, "^a{5}", "aaaaaa");
TEST_NOT_MATCH(68, "^a{5}$", "aaaaaa");

TEST_MATCH(69, "a*", "aaa");
TEST_MATCH(70, "a+", "aaa");
TEST_MATCH(71, "a*", "");
TEST_MATCH(72, "a+", "a");

TEST_MATCH(73, "a*$", "aaa");
TEST_MATCH(74, "a+$", "aaa");
TEST_MATCH(75, "a*$", "");
TEST_MATCH(76, "a+$", "a");

TEST_MATCH(77, "a*xb", "aaxb");
TEST_MATCH(78, "a+xb", "aaxb");
TEST_MATCH(79, "a*xb", "xb");
TEST_MATCH(80, "a+xb", "axb");

TEST_MATCH(81, "a*ab", "aaab");
TEST_MATCH(82, "a+ab", "aaab");
TEST_MATCH(83, "a*ab", "ab");
TEST_MATCH(84, "a+ab", "aab");

TEST_NOT_MATCH(85, "^a{2,5}ab", "aab");
TEST_MATCH(86, "^a{2,5}ab", "aaab");
TEST_MATCH(87, "^a{2,5}ab", "aaaab");
TEST_MATCH(88, "^a{2,5}ab", "aaaaab");
TEST_MATCH(89, "^a{2,5}ab", "aaaaaab");
TEST_NOT_MATCH(90, "^a{2,5}ab", "aaaaaaab");

TEST_MATCH(91, "(abc)", "abc");
TEST_MATCH(92, "(abc)+", "abc");
TEST_MATCH(93, "(abc)+", "abcabc");
TEST_MATCH(94, "(abc)+", "abcabcabc");

TEST_MATCH(95, "(?<name>abc)", "abc");
TEST_MATCH(96, "(?<name>abc)+", "abc");
TEST_MATCH(97, "(?<name>abc)+", "abcabc");
TEST_MATCH(98, "(?<name>abc)+", "abcabcabc");
TEST_NOT_MATCH(99, "(?<name>abc)+", "name");





TEST_MATCH(101, "^([0-9]+[a-z]+)+", "123abc456def");



TEST_MATCH(102, "^([0-9]++[a-z]++)+", "123abc456def");



TEST_SEARCH(103, "^([0-9]+?[a-z]+?)+", "123abc456def");



TEST_MATCH(104, "^([0-9]+?[a-z]++)+", "123abc456def");






TEST_MATCH(105, "^([a-z]+):\\g{1}$", "abc:abc"sv);

TEST_NOT_MATCH(106, "^([a-z]+):\\g{1}$", "abc:abce"sv);
TEST_MATCH(107, "^([a-z]+)\\g{1}$", "abcabc"sv);
TEST_NOT_MATCH(108, "^([a-z]+)\\g{1}$", "abcabcd"sv);

TEST_MATCH(109, "^([a-z]+)\\g{-1}$", "abcabc"sv);


TEST_MATCH(110, "^(?<text>[a-z]+):\\g{text}$", "abc:abc"sv);

TEST_MATCH(111, "^abc$", "abc");






TEST_MATCH(112, "\\[\\]", "[]");

TEST_MATCH(113, "a+(?!b)", "aaaaaa");
TEST_MATCH(114, "a+(?!b).", "aaaaaac");
TEST_MATCH(115, "a+(?=b).", "aaaaaab");

TEST_NOT_MATCH(116, "a++a", "aaa"sv);
TEST_MATCH(117, "a++a*+", "aaa"sv);

TEST_MATCH(118, "^(\\w+)", "WORD");


TEST_MATCH(203, "(?=foo)foo", "foo");
TEST_MATCH(204, "(?!notfoo)foo", "foo");

TEST_MATCH(205, "ab(?<=ab)foo", "abfoo");
TEST_MATCH(206, "ab(?<!foo)foo", "abfoo");

// modes
TEST_MATCH(207, "(?i)AB(?c)AB", "abAB");

// bug

TEST_MATCH(210, "x+?", "x");
TEST_MATCH(211, "x+", "x");
TEST_MATCH(212, "x+?", L"x");
TEST_MATCH(213, "x+", L"x");
TEST_MATCH(214, "x+?", u8"x");
TEST_MATCH(215, "x+", u8"x");
TEST_SEARCH(216, "(?<!a)b", "xb");
TEST_SEARCH(217, "(?<!a)b", L"xb");
TEST_SEARCH(218, "(?<!a)b", u8"xb");
// TODO need to check this out...
//TEST_NOT_SEARCH(219, u8"(?<!č)b", u8"čb");
//TEST_SEARCH(220, u8"(?<=č)b", u8"čb");
TEST_SEARCH(221, u8"(?<!ě)b", u8"čb");
TEST_NOT_SEARCH(222, u8"(?<=ě)b", u8"čb");

//atomic groups (yet unsupported)
TEST_MATCH(223, "(?>abc)?", "abc");
TEST_MATCH(224, "(?>abc)?", "");

TEST_MATCH(225, R"( ?[\p{N}])", " 1");
TEST_MATCH(226, R"( ?\p{N})", " 1");
TEST_MATCH(227, R"( ?\p{N}+)", " 1234");

// issue #339 (rotate didn't rotate inside of selection)
TEST_SEARCH(228, "(?<=ba|cd)s", "bas"); 
TEST_NOT_SEARCH(229, "(?<!ba|cd)s", "bas"); // negative means both "ba|cd most not be there"
TEST_SEARCH(230, "(?<=ba|cd)s", "cds"); 
TEST_NOT_SEARCH(231, "(?<!ba|cd)s", "cds"); // negative means both "ba|cd most not be there"

// issue #341 (negative empty set is any character)
TEST_MATCH(232, "[^]", "a");
TEST_NOT_MATCH(233, "[^]", "");
TEST_MATCH(234, "[^]+", "x");
TEST_MATCH(235, "[^]?", "");

// issue #357 (unsigned chars vs signed chars)
TEST_MATCH(236, "«««", "«««");

// issue #360 (lookbehind with repeaters)
TEST_SEARCH(237, "(?<=a{2})b", "aab");
TEST_NOT_SEARCH(238, "(?<=a{2})b", "ab");
TEST_SEARCH(239, "(?<=a{2})b", L"aab");
TEST_NOT_SEARCH(240, "(?<=a{2})b", L"ab");
TEST_SEARCH(241, "(?<=a{2})b", "aab"sv);
TEST_SEARCH(242, "(?<=a{2})b", u8"aab");
TEST_NOT_SEARCH(243, "(?<=a{2})b", u8"ab");

TEST_SEARCH(244, "(?<!a{2})b", "ab");
TEST_NOT_SEARCH(245, "(?<!a{2})b", "aab");
TEST_SEARCH(246, "(?<!a{2})b", "b");

TEST_SEARCH(247, "(?<=a{2,4})b", "aab");
TEST_SEARCH(248, "(?<=a{2,4})b", "aaaab");
TEST_NOT_SEARCH(249, "(?<=a{2,4})b", "ab");
TEST_SEARCH(250, "(?<=a{1,})b", "aaab");
TEST_NOT_SEARCH(251, "(?<=a{1,})b", "b");

TEST_SEARCH(252, "(?<=a+)b", "aab");
TEST_NOT_SEARCH(253, "(?<=a+)b", "b");
TEST_SEARCH(254, "(?<=a*)b", "b");
TEST_SEARCH(255, "(?<=a*)b", "aab");
TEST_SEARCH(256, "(?<=a?)b", "b");
TEST_SEARCH(257, "(?<=a?)b", "ab");

TEST_SEARCH(258, "(?<=a+?)b", "aab");
TEST_NOT_SEARCH(259, "(?<=a+?)b", "b");
TEST_SEARCH(260, "(?<=a*?)b", "b");
TEST_SEARCH(261, "(?<=a??" ")b", "ab");
TEST_SEARCH(262, "(?<=a{2,4}?)b", "aaab");
TEST_NOT_SEARCH(263, "(?<=a{2,4}?)b", "ab");

TEST_SEARCH(264, "(?<=a++)b", "aab");
TEST_NOT_SEARCH(265, "(?<=a++)b", "b");
TEST_SEARCH(266, "(?<=a*+)b", "b");
TEST_SEARCH(267, "(?<=a?+)b", "ab");
TEST_SEARCH(268, "(?<=a{2,4}+)b", "aaab");
TEST_NOT_SEARCH(269, "(?<=a{2,4}+)b", "ab");

// backtracking greedy repeat inside lookbehind (colliding first sets)
TEST_SEARCH(270, "(?<=aa{1,3})b", "aab");
TEST_NOT_SEARCH(271, "(?<=aa{1,3})b", "ab");
TEST_SEARCH(272, "(?<=aa+)b", "aab");
TEST_NOT_SEARCH(273, "(?<=aa+)b", "ab");
TEST_SEARCH(274, "(?<=a+a)b", "aab");

// groups, alternations, concatenations inside lookbehind
TEST_SEARCH(275, "(?<=(?:ab){2})c", "ababc");
TEST_NOT_SEARCH(276, "(?<=(?:ab){2})c", "abc");
TEST_NOT_SEARCH(277, "(?<=(?:ab){2})c", "baabc");
TEST_SEARCH(278, "(?<=(ab){2})c", "ababc");
TEST_NOT_SEARCH(279, "(?<=(ab){2})c", "abc");
TEST_NOT_SEARCH(280, "(?<!(ab){2})c", "ababc");
TEST_SEARCH(281, "(?<!(ab){2})c", "abc");
TEST_SEARCH(282, "(?<=a{2}|b{3})c", "aac");
TEST_SEARCH(283, "(?<=a{2}|b{3})c", "bbbc");
TEST_NOT_SEARCH(284, "(?<=a{2}|b{3})c", "bbc");
TEST_MATCH(285, "a+(?<=a{2})b", "aab");
TEST_NOT_MATCH(286, "a+(?<=a{2})b", "ab");
TEST_MATCH(287, "(?>a+)(?<=a{2})b", "aab");
TEST_SEARCH(288, "(?<=(?>a+))b", "aab");

#if CTRE_CNTTP_COMPILER_CHECK
static_assert(ctre::search<"(?<=(ab))c">("abc"sv).get<1>() == "ab"sv);
static_assert(ctre::search<"(?<=(ab){2})c">("ababc"sv).get<1>() == "ab"sv);
static_assert(ctre::search<"(?<=(a)(b))c">("abc"sv).get<1>() == "a"sv);
static_assert(ctre::search<"(?<=(a)(b))c">("abc"sv).get<2>() == "b"sv);
static_assert(ctre::search<"(?<=(?<pair>ab))c">("abc"sv).get<"pair">() == "ab"sv);
static_assert(ctre::match<"(x)a+(?<=a{2})b">("xaab"sv).get<1>() == "x"sv);
static_assert(ctre::match<"(a+)(?<=a{2})(b)">("aab"sv).get<1>() == "aa"sv);
static_assert(ctre::match<"(a+)(?<=a{2})(b)">("aab"sv).get<2>() == "b"sv);
static_assert(ctre::search<"([a-z]+)(?<=\\g{1})b">("ab"sv).get<1>() == "a"sv);
static_assert(ctre::search<"(?<=a{2})b">("aab"sv) == "b"sv);
static_assert(!ctre::search<"(?<!(ab){2})c">("abc"sv).get<1>());
static_assert(!ctre::search<"(?<=(a)?)b">("b"sv).get<1>());
static_assert(ctre::search<"(?<=(a{2,4}))b">("aaaab"sv).get<1>() == "aaaa"sv);
static_assert(ctre::search<"(?<=(a{2,4}?))b">("aaaab"sv).get<1>() == "aa"sv);
static_assert([]() constexpr {
	auto m = ctre::search<"(?<=x(a)|y(a))c">("yac"sv);
	return static_cast<bool>(m) && !m.get<1>() && m.get<2>() == "a"sv;
}());
static_assert([]() constexpr {
	auto m = ctre::search<"(?<=x(a)|y(a))c">("xac"sv);
	return static_cast<bool>(m) && m.get<1>() == "a"sv && !m.get<2>();
}());
static_assert([]() constexpr {
	auto m = ctre::search<"(?<=())a">("a"sv);
	return static_cast<bool>(m) && static_cast<bool>(m.get<1>()) && m.get<1>().view().empty();
}());
#if defined(__cpp_char8_t) && __cpp_char8_t >= 201811 && defined(CTRE_ENABLE_UTF8_RANGE)
static_assert(ctre::search<"(?<=(ab))c">(u8"abc").get<1>() == u8"ab"sv);
static_assert(ctre::search<"([a-z]+)(?<=\\g{1})b">(u8"ab"sv));
static_assert(!ctre::search<"(a)(?<!\\g{1})b">(u8"ab"sv));
static_assert(ctre::search<"(a)x(?<!\\g{1})b">(u8"axb"sv));
static_assert(ctre::search<u8"(αβ)(?<=\\g{1})γ">(u8"αβγ"sv));
static_assert(ctre::search<"()(?<=\\g{1})a">(u8"a"sv));
static_assert([]() constexpr {
	auto m = ctre::search<"(a)b(?<=(b))c">(u8"abc"sv);
	return static_cast<bool>(m) && m.get<1>() == u8"a"sv && m.get<2>() == u8"b"sv;
}());
static_assert(ctre::search<u8"(?<=α{2})β">(u8"ααβ"sv));
static_assert(!ctre::search<u8"(?<=α{2})β">(u8"αβ"sv));
static_assert(ctre::search<u8"(?<=(αβ))γ">(u8"αβγ"sv).get<1>() == u8"αβ"sv);
static_assert(ctre::search<u8"(?<=(😀a))x">(u8"😀ax"sv).get<1>() == u8"😀a"sv);
#endif
static_assert([]() constexpr {
	auto [whole, g1, g2] = ctre::search<"(?<=(a)(b))c">("abc"sv);
	return whole == "c"sv && g1 == "a"sv && g2 == "b"sv;
}());
static_assert([]() constexpr {
	size_t count = 0;
	for (auto m : ctre::search_all<"(?<=a{2})b">("aab_ab_aaab"sv)) {
		if (m.view() != "b"sv) return false;
		++count;
	}
	return count == 2;
}());
static_assert([]() constexpr {
	size_t count = 0;
	for (auto m : ctre::search_all<L"(?<=a{2})b">(L"aab")) {
		if (m.view() != L"b"sv) return false;
		++count;
	}
	return count == 1;
}());
#endif



