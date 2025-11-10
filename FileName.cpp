#include <iostream>
#include <cstdint>

//https://pc.watch.impress.co.jp/img/pcw/docs/2061/935/html/02_o.jpg.html
//what is this??

#if 0

/**/
typedef std::int8_t int1_t;// absolutely 1bit.so spec.
typedef std::int8_t sint1_t;// maybe 2bit.so spec.
typedef std::int8_t uint1_t;// mayhe 2bit.so spec.

const std::int8_t Kill1 = ~1;//maybe 0xfe;
const std::int8_t Kill2 = ~3;//maybe oxfd;


struct OneBit {
	int1_t Data;
	sint1_t Power;
};

template <class T,std::size_t N>
struct PointerList {
	T (*Pointer)[N] = {};
	std::size_t Sz = N;

};

struct BitList {
	OneBit* Bit;
	PointerList<OneBit, 32> After;//32 is maybe avove.
};

struct TagSanz {
	char Tag[6+2] = {'\0',};
	char Mess[12+2] = { '\0' };
};

struct Bit {
	OneBit Bit;
	BitList BL;
	TagSanz Tag;
};

int1_t And(const int1_t A, const int1_t B) {
	return (A & 1) and (B & 1);
}

int1_t Or(const int1_t A, const int1_t B) {
	return (A & 1) or (B & 1);
}
/* */
#else 
enum Bit {
	Drop=0,
	Rise=1,
	Maybe=3,
	NotInit,
	Ended,
};
enum Power {
	Off=0,
	On=1,
	Maype=2,
	Crash,
};

struct OneBit {
	Bit B = Bit::Maybe;
	Power P = Power::Maype;
};

template<std::size_t N>
struct PtrLst {
	OneBit (*Lst)[N];
	const std::size_t Sz = N;
};

template<std::size_t Chc=6>
struct TagSanz {
	char Tag[Chc + 1] = { 0, };
	char Mess[(Chc*2) + 1] = { 0, };
};

struct Bt {
	OneBit* Bt;
	PtrLst<32> PL; // 32 is avove?
};

struct TheBit {
	OneBit Bit;
	Bt BL;
	TagSanz<6> Tag;
};

Bit And(const Bit& A, const Bit& B) {
	bool AA = A == Bit::Drop;
	bool BB = B == Bit::Drop;

	return (A & B) ? Bit::Rise : Bit::Drop;	
}

Bit Or(const Bit& A, const Bit& B) {
	bool AA = A == Bit::Drop;
	bool BB = B == Bit::Drop;

	return (A | B) ? Bit::Rise : Bit::Drop;
}

#endif

TheBit And(const TheBit& A, const TheBit& B) {
	TheBit C{ { And(A.Bit.B,B.Bit.B),{}},{}, { "Test!",{} } };
	return C;
}

void Show(const TheBit& B) {

	std::cout <<"BitState:" << B.Bit.B << ':' << B.Bit.P << std::endl;
	std::cout <<"Pointer:" << B.BL.Bt << std::endl;
	for (std::size_t i = 0; i < B.BL.PL.Sz; i++) {
		std::cout << "Side."<<i<<":"<<B.BL.PL.Lst[i] << std::endl;
	}
	std::cout << "Word:" << B.Tag.Tag << ':' << B.Tag.Mess << std::endl;
}


int main() {
	TheBit BA;
	TheBit BB;

	auto BC = And(BA, BB);

	Show(BC);

	return 0;

	
}