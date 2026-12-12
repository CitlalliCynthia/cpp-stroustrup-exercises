#include <iostream>
#include <iomanip>
#include <bitset>

/*
3. Initialize a 32-bit signed integer with the bit patterns and print the result:
all zeros, all ones, alternating ones and zeros (starting with a leftmost one), 
alternating zeros and ones (starting with a leftmost zero), the 110011001100 . . .
pattern, the 001100110011 . . . pattern, the pattern of all-one bytes and all-zero
bytes starting with an all-one byte, the pattern of all-one bytes and all-zero 
bytes starting with an all-zero byte. Repeat that exercise with a 32-bit unsigned
integer.
*/


typedef int int32;
typedef unsigned int uint32;

template <typename T>
void print_pattern(const char* description, T value) {
    std::cout << std::left << std::setw(34) << description
        << " | Hex: 0x" << std::hex << std::setw(8) << std::setfill('0') << value
        << std::setfill(' ') << std::dec
        << " | Bin: " << std::bitset<32>(value)
        << " | Dec: " << value << '\n';
}

int main() {
    int32 s_all_zeros = 0x00000000;
    int32 s_all_ones = 0xffffffff;
    int32 s_alt_10 = 0xaaaaaaaa;
    int32 s_alt_01 = 0x55555555;
    int32 s_1100 = 0xcccccccc;
    int32 s_0011 = 0x33333333;
    int32 s_bytes_ff00 = 0xff00ff00;
    int32 s_bytes_00ff = 0x00ff00ff;

    std::cout << "--- 32-BIT SIGNED INTEGER ---\n";
    print_pattern("All zeros", s_all_zeros);
    print_pattern("All ones", s_all_ones);
    print_pattern("Alternating 1010...", s_alt_10);
    print_pattern("Alternating 0101...", s_alt_01);
    print_pattern("Pattern 11001100...", s_1100);
    print_pattern("Pattern 00110011...", s_0011);
    print_pattern("Bytes 11111111 00000000...", s_bytes_ff00);
    print_pattern("Bytes 00000000 11111111...", s_bytes_00ff);

    std::cout << "\n";

    uint32 u_all_zeros = 0x00000000u;
    uint32 u_all_ones = 0xffffffffu;
    uint32 u_alt_10 = 0xaaaaaaaau;
    uint32 u_alt_01 = 0x55555555u;
    uint32 u_1100 = 0xccccccccu;
    uint32 u_0011 = 0x33333333u;
    uint32 u_bytes_ff00 = 0xff00ff00u;
    uint32 u_bytes_00ff = 0x00ff00ffu;

    std::cout << "--- 32-BIT UNSIGNED INTEGER ---\n";
    print_pattern("All zeros", u_all_zeros);
    print_pattern("All ones", u_all_ones);
    print_pattern("Alternating 1010...", u_alt_10);
    print_pattern("Alternating 0101...", u_alt_01);
    print_pattern("Pattern 11001100...", u_1100);
    print_pattern("Pattern 00110011...", u_0011);
    print_pattern("Bytes 11111111 00000000...", u_bytes_ff00);
    print_pattern("Bytes 00000000 11111111...", u_bytes_00ff);

    return 0;
}