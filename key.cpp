#include <iostream>

// use exponentiation with square root
// fit every product of 64bit * 64 bit multiplication into 128bit number, then modulo and cast back into 64bit number
unsigned long long modexp(unsigned long long power, unsigned long long base, unsigned long long prime){
	unsigned long long res = 1;
	while (power > 0){
		// if odd
		if (power & 1){
			__uint128_t temp = (__uint128_t)res * base;
			res = (unsigned long long)(temp % prime);
		}
		__uint128_t temp = (__uint128_t)base * base;
		base = (unsigned long long)(temp % prime);
		// divide by 2
		power >>= 1;
	}
	return res;
}


int main(){
	// asymmetric encryption
	// Diffie-Hellman key exchange
	// limited to 64bit numbers, add functionality for 2048bits later?
	unsigned long long prime = 0x7FFFFFFFFFFFFFE7;
	unsigned long long proot = 5;

	// alice's secret key
	unsigned long long asecretkey = 132452345234123514;
	// bob's secret key
	unsigned long long bsecretkey = 345352345235243235;

	// calculate public keys
	// alice:
	unsigned long long apublickey = modexp(asecretkey, proot, prime); 
	// bob:
	unsigned long long bpublickey = modexp(bsecretkey, proot, prime); 

	// exchange public keys
	// calculate shared combined key
	// alice:
	unsigned long long acombinedkey = modexp(asecretkey, bpublickey, prime); 
	// bob:
	unsigned long long bcombinedkey = modexp(bsecretkey, apublickey, prime); 

	// both parties should arrive at the shared secret number
	std::cout << "Prime root : " << proot << "\nPrime number: " << prime << std::endl;
	std::cout << "Alice's secret key: " << asecretkey << "\nBob's secret key: " << bsecretkey << std::endl;
	std::cout << "Alice's public key: " << apublickey << "\nBob's public key: " << bpublickey << std::endl;
	std::cout << "Alice's combined key: " << acombinedkey << "\nBob's combined key: " << bcombinedkey << std::endl;

	// now alice and bob share the same secret combined key and can proceed to symmetric encryption

	return 0;
}
