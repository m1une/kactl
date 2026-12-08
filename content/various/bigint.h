/**
 * Author: miie
 * Date: 2026-12-02
 * License: CC0
 * Source: Boost.Multiprecision
 * Description: Boost.Multiprecision を用いた多倍長数の使用例。
 * 可変長・固定長整数と、10進の多倍長浮動小数点数を扱う。
 */
#include <bits/stdc++.h> /// keep-include
#include <boost/multiprecision/cpp_int.hpp> /// keep-include
#include <boost/multiprecision/cpp_dec_float.hpp> /// keep-include

using namespace std;
using namespace boost::multiprecision;

int main() {
	// 桁数可変の多倍長整数。
	cpp_int a("123456789012345678901234567890");
	cpp_int power = cpp_int(1) << 10000;
	cout << a * a << '\n';
	cout << power << '\n';

	// 固定 1024 bit の符号付き・符号なし整数。
	int1024_t fixed = 1;
	fixed <<= 1000;
	uint1024_t unsigned_fixed("12345678901234567890");
	cout << fixed << '\n';
	cout << unsigned_fixed << '\n';

	// 独自の固定 bit 数も定義できる。unchecked/checked は範囲超過時に切り詰める/例外を出す。
	using int2048_t = number<cpp_int_backend<2048, 2048,
		signed_magnitude, unchecked, void>>;
	int2048_t wide = 1;
	wide <<= 2000;
	cout << wide << '\n';

	// 10進100桁の浮動小数点数。定数は文字列から作ると精度を失わない。
	cpp_dec_float_100 two("2");
	cout << setprecision(100) << sqrt(two) << '\n';

	// 任意の10進桁数を指定した浮動小数点数。
	using float1000 = number<cpp_dec_float<1000>>;
	float1000 pi = acos(float1000(-1));
	cout << setprecision(1000) << pi << '\n';
}
