#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <string_view>

using Bitboard = std::uint64_t;
using Square = int;

enum Colour { White, Black };
enum PieceType { Pawn, Knight, Bishop, Rook, Queen, King };

enum Piece : std::uint8_t { Empty = 0, WP = 1, WN, WB, WR, WQ, WK, BP = 9, BN, BB, BR, BQ, BK };

constexpr Square square(int file, int rank) {
    assert(file >= 0 && file < 8 && rank >= 0 && rank < 8);
    return rank * 8 + file; // A1 = 0, H8 = 63
}

constexpr Bitboard bit(Square s) {
    assert(s >= 0 && s < 64);
    return Bitboard{1} << s;
}

constexpr Colour colourOf(Piece p) {
    assert(p != Empty);
    return static_cast<Colour>(p >> 3);
}

constexpr PieceType typeOf(Piece p) {
    assert(p != Empty);
    return static_cast<PieceType>((p & 7) - 1);
}

class Position {
    std::array<Piece, 64> board{};
    std::array<Bitboard, 6> byType{};
    std::array<Bitboard, 2> byColour{};

    void put(Piece p, Square s) {
        const Bitboard mask = bit(s);
        assert(p != Empty && board[s] == Empty);
        board[s] = p;
        byType[typeOf(p)] |= mask;
        byColour[colourOf(p)] |= mask;
    }

    void remove(Square s) {
        const Bitboard mask = bit(s);
        const Piece p = board[s];
        assert(p != Empty);
        board[s] = Empty;
        byType[typeOf(p)] &= ~mask;
        byColour[colourOf(p)] &= ~mask;
    }

public:
    Position() {
        constexpr Piece white[] = {WR, WN, WB, WQ, WK, WB, WN, WR};
        constexpr Piece black[] = {BR, BN, BB, BQ, BK, BB, BN, BR};

        for (int file = 0; file < 8; ++file) {
            put(white[file], square(file, 0));
            put(WP, square(file, 1));
            put(BP, square(file, 6));
            put(black[file], square(file, 7));
        }
    }

    Piece pieceAt(Square s) const {
        assert(s >= 0 && s < 64);
        return board[s];
    }

    Bitboard pieces(Colour c, PieceType t) const {
        return byColour[c] & byType[t];
    }

    Bitboard occupied() const {
        return byColour[White] | byColour[Black];
    }

    void relocate(Square from, Square to) {
        const Piece p = pieceAt(from);
        assert(p != Empty && pieceAt(to) == Empty);
        remove(from);
        put(p, to);
    }
};

// Print the board from White’s perspective.
void printBoard(const Position& pos) {
    constexpr std::string_view symbols = ".PNBRQK??pnbrqk";
    for (int rank = 7; rank >= 0; --rank) {
        std::cout << rank + 1 << "  ";
        for (int file = 0; file < 8; ++file) {
            std::cout << symbols[pos.pieceAt(square(file, rank))] << ' ';
        }
        std::cout << '\n';
    }
    std::cout << "\n   a b c d e f g h\n\n";
}

int main() {
    Position pos;
    printBoard(pos);

    assert(std::popcount(pos.occupied()) == 32);
    assert(pos.pieces(White, Pawn) == 0xFF00ULL);

    constexpr Square e2 = square(4, 1);
    constexpr Square e4 = square(4, 3);
    pos.relocate(e2, e4);

    assert(pos.pieceAt(e2) == Empty && pos.pieceAt(e4) == WP);
    assert(pos.pieces(White, Pawn) == ((0xFF00ULL & ~bit(e2)) | bit(e4)));
    assert(std::popcount(pos.occupied()) == 32);
    printBoard(pos);
}
