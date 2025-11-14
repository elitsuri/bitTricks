#include <iostream>
#include <bitset>
#include <cstdint>

using namespace std;

// =====================================================
// 1. Count number of set bits (naive, bit-by-bit)
// =====================================================
int countSetBitsBasic(uint32_t x)
{
    int count = 0;

    while (x != 0) 
    {
        // Check the least significant bit (LSB)
        if (x & 1u) 
            ++count;  
        // Shift right to check the next bit
        x >>= 1;
    }

    return count;
}

// =====================================================
// 2. Count number of set bits (Brian Kernighan's trick)
//    Each iteration clears the lowest set bit.
// =====================================================
int countSetBitsFast(uint32_t x) 
{
    int count = 0;

    while (x != 0) 
    {
        // This operation clears the lowest set bit
        x &= (x - 1);
        ++count;
    }

    return count;
}

// =====================================================
// 3. Check if a number is a power of two
//    Condition: exactly one bit is set.
//    For x > 0, (x & (x - 1)) == 0  <=> power of two
// =====================================================
bool isPowerOfTwo(uint32_t x) 
{
    if (x == 0) 
    
        return false;   
    return ((x & (x - 1)) == 0);
}

// =====================================================
// 4. Reverse bits of a 32-bit integer.
//    Example: 000...0101  -> 1010...000
// =====================================================
uint32_t reverseBits32(uint32_t x) {
    uint32_t result = 0;

    for (int i = 0; i < 32; ++i) 
    {
        // Shift result left to make room for the next bit
        result <<= 1;
        // Copy the least significant bit of x into result
        result |= (x & 1u);
        // Shift x right to process the next bit
        x >>= 1;
    }

    return result;
}

// =====================================================
// 5. Get index of most significant set bit (MSB).
//    Returns -1 if x == 0.
//    Index is 0-based from LSB (bit 0 is least significant).
// =====================================================
int msbIndex(uint32_t x) 
{
    int index = 0;

    if (x == 0) 
        return -1;
    
    while (x >>= 1) 
        ++index;
    
    return index;
}

// =====================================================
// 6. Swap odd and even bits in a 32-bit integer.
//    Bit 0 <-> 1, 2 <-> 3, 4 <-> 5, ...
//
//    Mask even bits:  0xAAAAAAAA (1010...1010)
//    Mask odd bits:   0x55555555 (0101...0101)
// =====================================================
uint32_t swapOddEvenBits(uint32_t x) 
{
    uint32_t evenBits = x & 0xAAAAAAAAu;  // bits in even positions (0-based from MSB perspective)
    uint32_t oddBits = x & 0x55555555u;  // bits in odd positions

    evenBits >>= 1;   // move even bits to odd positions
    oddBits <<= 1;   // move odd bits to even positions

    return (evenBits | oddBits);
}

// =====================================================
// Helper: print a 32-bit number in binary, nicely.
// =====================================================
void printBinary(uint32_t x, const string& label) 
{
    cout << label << " = " << x << " (bin: " << bitset<32>(x) << ")\n";
}

// =====================================================
// MAIN: simple demo for all functions.
// In an interview you usually don't write full main,
// but for practice it's very useful.
// =====================================================
int main() 
{
    uint32_t x;

    cout << "Enter a non-negative integer (0 .. 2^32-1): ";
    if (!(cin >> x)) 
    {
        cerr << "Invalid input.\n";
        return 1;
    }

    cout << "\n=== BIT OPERATIONS DEMO ===\n\n";

    printBinary(x, "Input");

    // 1) Count bits
    int basicCount = countSetBitsBasic(x);
    int fastCount = countSetBitsFast(x);
    cout << "Set bits (basic): " << basicCount << "\n";
    cout << "Set bits (fast) : " << fastCount << "\n\n";

    // 2) Power of two
    cout << "Is power of two? " << (isPowerOfTwo(x) ? "YES" : "NO") << "\n\n";

    // 3) Reverse bits
    uint32_t reversed = reverseBits32(x);
    printBinary(reversed, "Reversed bits");

    // 4) Most significant set bit index
    int msb = msbIndex(x);
    cout << "MSB index (0-based from LSB, -1 if none): " << msb << "\n\n";

    // 5) Swap odd/even bits
    uint32_t swapped = swapOddEvenBits(x);
    printBinary(swapped, "After swapping odd/even bits");

    cout << "\n===========================\n";

    cin.get();
    cin.get();
    return 0;
}
