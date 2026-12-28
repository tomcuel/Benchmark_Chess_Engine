#include "Board.h"
#include "../Alpha_Beta/Pieces_Squares_Tables.h"


bit_board* bitboards;
int piece_square_scores[2];
// the piece square table of each type of piece (NULL for the ones that aren't in piece_square_scores)
static const int (*const piece_square_tables[NUMBER_OF_BIBOARD])[BOARD_SIZE] = {
    [KNIGHT_WHITE] = whiteKnight_PST, [BISHOP_WHITE] = whiteBishop_PST, [ROOK_WHITE] = whiteRook_PST, [QUEEN_WHITE] = whiteQueen_PST,
    [KNIGHT_BLACK] = blackKnight_PST, [BISHOP_BLACK] = blackBishop_PST, [ROOK_BLACK] = blackRook_PST, [QUEEN_BLACK] = blackQueen_PST,
};
Captured_Pieces_and_Score* captured_pieces_and_score;


void create_captured_pieces_and_score() {
    
    // Allocating memory for the captured pieces and the score
    captured_pieces_and_score = (Captured_Pieces_and_Score*)malloc(sizeof(Captured_Pieces_and_Score));
    // Checking if the malloc failed
    if (captured_pieces_and_score == NULL) {
        printf("Error: malloc failed in captured_pieces_and_score\n");
        return;
    }

    // Allocating memory for the white captured pieces
    captured_pieces_and_score->white_capture_pieces = (int*)malloc(NUMBER_OF_PIECES_TAKENABLE_PER_COLOR * sizeof(int));
    // Checking if the malloc failed
    if (captured_pieces_and_score->white_capture_pieces == NULL) {
        printf("Error: malloc failed in white_capture_pieces\n");
        return;
    }

    // Allocating memory for the black captured pieces
    captured_pieces_and_score->black_capture_pieces = (int*)malloc(NUMBER_OF_PIECES_TAKENABLE_PER_COLOR * sizeof(int));
    // Checking if the malloc failed
    if (captured_pieces_and_score->black_capture_pieces == NULL) {
        printf("Error: malloc failed in black_capture_pieces\n");
        return;
    }

    // initializing the captured pieces and the score
    captured_pieces_and_score->max_number_of_pieces_per_color = NUMBER_OF_PIECES_TAKENABLE_PER_COLOR;
    captured_pieces_and_score->number_of_white_captured_pieces = 0;
    captured_pieces_and_score->number_of_black_captured_pieces = 0;
    captured_pieces_and_score->players_that_is_winning = Undetermined;
    captured_pieces_and_score->score = 0;

    // initializing the captured pieces to NOTHING
    for (int i = 0; i < NUMBER_OF_PIECES_TAKENABLE_PER_COLOR; i++) {
        captured_pieces_and_score->white_capture_pieces[i] = NOTHING;
        captured_pieces_and_score->black_capture_pieces[i] = NOTHING;
    }

}


void reset_captured_pieces_and_score() {
    
    // initializing the captured pieces and the score
    captured_pieces_and_score->number_of_white_captured_pieces = 0;
    captured_pieces_and_score->number_of_black_captured_pieces = 0;
    captured_pieces_and_score->players_that_is_winning = Undetermined;
    captured_pieces_and_score->score = 0;

    // initializing the captured pieces to NOTHING
    for (int i = 0; i < captured_pieces_and_score->max_number_of_pieces_per_color; i++) {
        captured_pieces_and_score->white_capture_pieces[i] = NOTHING;
        captured_pieces_and_score->black_capture_pieces[i] = NOTHING;
    }

}


void destroy_captured_pieces_and_score() {
    
    // if the captured pieces and the score is not NULL (malloc error), we can free it
    if (captured_pieces_and_score != NULL) {
        // if the white captured pieces is not NULL (malloc error), we can free it
        if (captured_pieces_and_score->white_capture_pieces != NULL) {
            free(captured_pieces_and_score->white_capture_pieces);
        }
        // if the black captured pieces is not NULL (malloc error), we can free it
        if (captured_pieces_and_score->black_capture_pieces != NULL) {
            free(captured_pieces_and_score->black_capture_pieces);
        }
        free(captured_pieces_and_score);
    }

}


int get_value_of_piece(int piece) {
    
    // return the value of the piece
    if (piece == PAWN_WHITE || piece == PAWN_BLACK) {
        return PAWN_VALUE;
    }
    if (piece == KNIGHT_WHITE || piece == KNIGHT_BLACK) {
        return KNIGHT_VALUE;
    }
    if (piece == BISHOP_WHITE || piece == BISHOP_BLACK) {
        return BISHOP_VALUE;
    }
    if (piece == ROOK_WHITE || piece == ROOK_BLACK) {
        return ROOK_VALUE;
    }
    if (piece == QUEEN_WHITE || piece == QUEEN_BLACK) {
        return QUEEN_VALUE;
    }
    if (piece == KING_WHITE || piece == KING_BLACK) {
        return KING_VALUE;
    }
    return 0;

}


void init_bitboards() {
    
    // Allocating memory for the bitboards array
    bitboards = (bit_board*)malloc(NUMBER_OF_BIBOARD * sizeof(bit_board));
    // Checking if the malloc failed
    if (bitboards == NULL) {
        printf("Error: malloc failed in bitboards\n");
        return;
    }

    reset_bitboards();

}


void reset_bitboards() {
    
    // initializing again the bitboards
    // the white pieces
    bitboards[PAWN_WHITE] = 0x000000000000FF00ULL;
    bitboards[KNIGHT_WHITE] = 0x0000000000000042ULL;
    bitboards[BISHOP_WHITE] = 0x0000000000000024ULL;
    bitboards[ROOK_WHITE] = 0x0000000000000081ULL;
    bitboards[QUEEN_WHITE] = 0x0000000000000008ULL;
    bitboards[KING_WHITE] = 0x0000000000000010ULL;
    bitboards[WHITE_PIECES] = 0x000000000000FFFFULL;
    // the black pieces
    bitboards[PAWN_BLACK] = 0x00FF000000000000ULL;
    bitboards[KNIGHT_BLACK] = 0x4200000000000000ULL;
    bitboards[BISHOP_BLACK] = 0x2400000000000000ULL;
    bitboards[ROOK_BLACK] = 0x8100000000000000ULL;
    bitboards[QUEEN_BLACK] = 0x0800000000000000ULL;
    bitboards[KING_BLACK] = 0x1000000000000000ULL;
    bitboards[BLACK_PIECES] = 0xFFFF000000000000ULL;
    // the content of the squares
    update_squares_from_bitboards();

}


void destroy_bitboards() {
    
    // if the bitboards array is not NULL (malloc error), we can free it
    if (bitboards != NULL) {
        free(bitboards);
    }

}


// Function to get the piece square score of a piece (0 for a pawn or a king)
static inline int get_piece_square_score(int type_piece, int square) {

    const int (*table)[BOARD_SIZE] = piece_square_tables[type_piece];
    return (table != NULL) ? table[7-get_rank(square)][get_file(square)] : 0;

}


void update_squares_from_bitboards() {

    piece_square_scores[WHITE] = 0;
    piece_square_scores[BLACK] = 0;

    for (int square = 0; square < NUMBER_SQUARES; square++) {
        pieces_on_squares[square] = NOTHING;
    }
    for (int type_piece = PAWN_WHITE; type_piece <= KING_BLACK; type_piece++) {
        // the bitboard with all the white pieces is in the middle of the other ones
        if (type_piece == WHITE_PIECES) {
            continue;
        }
        bit_board pieces = bitboards[type_piece];
        while (pieces) {
            int square = __builtin_ctzll(pieces);
            pieces_on_squares[square] = type_piece;
            piece_square_scores[(type_piece < WHITE_PIECES) ? WHITE : BLACK] += get_piece_square_score(type_piece, square);
            pieces &= pieces - 1;
        }
    }

}


void put_piece(int type_piece, int square) {

    bit_board square_mask = 1ULL << square;
    bitboards[type_piece] |= square_mask;
    bitboards[(type_piece < WHITE_PIECES) ? WHITE_PIECES : BLACK_PIECES] |= square_mask;
    pieces_on_squares[square] = type_piece;
    piece_square_scores[(type_piece < WHITE_PIECES) ? WHITE : BLACK] += get_piece_square_score(type_piece, square);

}


void remove_piece(int square) {

    int type_piece = pieces_on_squares[square];
    if (type_piece == NOTHING) {
        return;
    }
    bit_board square_mask = 1ULL << square;
    bitboards[type_piece] &= ~square_mask;
    bitboards[(type_piece < WHITE_PIECES) ? WHITE_PIECES : BLACK_PIECES] &= ~square_mask;
    pieces_on_squares[square] = NOTHING;
    piece_square_scores[(type_piece < WHITE_PIECES) ? WHITE : BLACK] -= get_piece_square_score(type_piece, square);

}


void move_piece(int from, int to) {

    int type_piece = pieces_on_squares[from];
    remove_piece(from);
    put_piece(type_piece, to);

}


void move_rook_during_castle(int from, int to) {

    // short castle : the rook goes from the h file to the f file
    if (to > from) {
        move_piece(from + 3, from + 1);
    }
    // long castle : the rook goes from the a file to the d file
    else {
        move_piece(from - 4, from - 1);
    }

}


void undo_rook_move_during_castle(int from, int to) {

    if (to > from) {
        move_piece(from + 1, from + 3);
    }
    else {
        move_piece(from - 1, from - 4);
    }

}


void make_move(int from, int to, int flag) {

    // the piece that is taken leaves the board first, for an en passant it isn't on the arrival square
    if (flag == En_Passant_Flag) {
        remove_piece((game_settings->color_of_player_that_is_playing == WHITE) ? to-8 : to+8);
    }
    else {
        remove_piece(to);
    }
    // we now make the move
    move_piece(from, to);
    // if there is a castle, we need to create the rook move linked to it
    if (flag == Castle_Flag) {
        move_rook_during_castle(from, to);
    }

}


void undo_move_on_board(const Log_Element* last_move) {

    int from = get_from_square(last_move->move_value);
    int to = get_to_square(last_move->move_value);
    int flag = get_flag(last_move->move_value);
    // the color that is playing now is the one of the piece that has been taken
    bool is_white_piece_taken = (game_settings->color_of_player_that_is_playing == WHITE);

    // making the move in the opposite way, a piece that comes from a promotion becomes a pawn again
    if (is_promotion_flag(flag)) {
        remove_piece(to);
        put_piece(is_white_piece_taken ? PAWN_BLACK : PAWN_WHITE, from);
    }
    else {
        move_piece(to, from);
    }
    // if there has been a capture, we need to put back the piece that has been taken (normal capture or en passant)
    if (last_move->captured_piece_type != NOTHING) {
        int captured_square = to;
        if (flag == En_Passant_Flag) {
            captured_square = is_white_piece_taken ? to+8 : to-8;
        }
        put_piece(last_move->captured_piece_type, captured_square);
    }
    // if there has been a castle, we need to put back the rook that has been moved
    if (flag == Castle_Flag) {
        undo_rook_move_during_castle(from, to);
    }

}


void update_score() {

    // updating the score
    int score = 0;
    for (int i = 0; i < captured_pieces_and_score->number_of_white_captured_pieces; i++) {
        score += get_value_of_piece(captured_pieces_and_score->white_capture_pieces[i]);
    }
    for (int i = 0; i < captured_pieces_and_score->number_of_black_captured_pieces; i++) {
        score -= get_value_of_piece(captured_pieces_and_score->black_capture_pieces[i]);
    }
    // a positive score means that more white pieces have been taken, a negative score means that more black pieces have been taken
    if (score > 0) {
        captured_pieces_and_score->players_that_is_winning = BLACK;
        captured_pieces_and_score->score = score / 100; // we divide the score by 100 to have a more readable score (as in the real chess game, not as the AI score)
    }
    else if (score < 0) {
        captured_pieces_and_score->players_that_is_winning = WHITE;
        captured_pieces_and_score->score = -score / 100; // we divide the score by 100 to have a more readable score (as in the real chess game, not as the AI score)
    }
    else {
        captured_pieces_and_score->players_that_is_winning = Undetermined;
        captured_pieces_and_score->score = 0;
    }

}


void update_captured_piece_and_score(int piece_taken_typen) {

    // if the piece captured is a white piece
    if (piece_taken_typen >= PAWN_WHITE && piece_taken_typen <= KING_WHITE) {
        // we add the piece to the white captured pieces
        captured_pieces_and_score->white_capture_pieces[captured_pieces_and_score->number_of_white_captured_pieces] = piece_taken_typen;
        // we increment the number of white captured pieces
        captured_pieces_and_score->number_of_white_captured_pieces++;
    }
    // if the piece captured is a black piece 
    else if (piece_taken_typen >= PAWN_BLACK && piece_taken_typen <= KING_BLACK) {
        // we add the piece to the black captured pieces
        captured_pieces_and_score->black_capture_pieces[captured_pieces_and_score->number_of_black_captured_pieces] = piece_taken_typen;
        // we increment the number of black captured pieces
        captured_pieces_and_score->number_of_black_captured_pieces++;
        // we increment the score depending on who is winning
    }

    // udpatin the score after the piece has been taken
    update_score();

}


void update_log(move move_value, int piece_taken_type) {

    chess_log->moves[chess_log->actual_size]->move_value = move_value;
    chess_log->moves[chess_log->actual_size]->captured_piece_type = piece_taken_type;
    chess_log->actual_size++;

}


void update_log_and_captured_piece_and_score(move move_value, int piece_taken_type) {
    
    // we update the log
    update_log(move_value, piece_taken_type);

    // we now update the captured piece and the score
    update_captured_piece_and_score(piece_taken_type);

}


void update_castle_in_log(int from, int to, int flag, int color_that_played_the_move) {
    // function only used when the castle has been done
    if (chess_log->actual_size == 0) {
        return;
    }

    // if a short castle has been done by white
    if (from == 4 && to == 6 && color_that_played_the_move == WHITE && flag == Castle_Flag) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, White_King_Moved_Flag);
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, White_Rook_H_Moved_Flag);
    }
    // if a long castle has been done by white
    else if (from == 4 && to == 2 && color_that_played_the_move == WHITE && flag == Castle_Flag) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, White_King_Moved_Flag);
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, White_Rook_A_Moved_Flag);
    }
    // if a short castle has been done by black
    else if (from == 60 && to == 62 && color_that_played_the_move == BLACK && flag == Castle_Flag) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, Black_King_Moved_Flag);
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, Black_Rook_H_Moved_Flag);
    }
    // if a long castle has been done by black
    else if (from == 60 && to == 58 && color_that_played_the_move == BLACK && flag == Castle_Flag) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, Black_King_Moved_Flag);
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, Black_Rook_A_Moved_Flag);
    }

}


void update_piece_movement_for_castle_in_log() {

    if (chess_log->actual_size == 0) {
        return;
    }

    // looking if the white rook H has moved (is not at the initial position)
    if (!(bitboards[ROOK_WHITE] & (1ULL << 7))) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, White_Rook_H_Moved_Flag);
    }
    // looking if the white rook A has moved (is not at the initial position)
    if (!(bitboards[ROOK_WHITE] & (1ULL << 0))) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, White_Rook_A_Moved_Flag);
    }
    // looking if the black rook H has moved (is not at the initial position)
    if (!(bitboards[ROOK_BLACK] & (1ULL << 63))) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, Black_Rook_H_Moved_Flag);
    }
    // looking if the black rook A has moved (is not at the initial position)
    if (!(bitboards[ROOK_BLACK] & (1ULL << 56))) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, Black_Rook_A_Moved_Flag);
    }
    // looking if the white king has moved (is not at the initial position)
    if (!(bitboards[KING_WHITE] & (1ULL << 4))) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, White_King_Moved_Flag);
    }
    // looking if the black king has moved (is not at the initial position)
    if (!(bitboards[KING_BLACK] & (1ULL << 60))) {
        set_castling_flag(&chess_log->moves[chess_log->actual_size-1]->castling_rights, Black_King_Moved_Flag);
    }

}


void update_castle_state_in_log(int from, int to, int flag, int color_of_player_that_will_play_next) {

    // if there is no move in the log, we can't update the castle state
    if (chess_log->actual_size == 0) {
        return;
    }

    // we copy the castle rights of the previous move that we will modify later
    if (chess_log->actual_size != 1) {
        chess_log->moves[chess_log->actual_size-1]->castling_rights = chess_log->moves[chess_log->actual_size-2]->castling_rights;
    }

    if (flag == Castle_Flag) {
        // needs for the castle to update the first part of the log
        update_castle_in_log(from, to, flag, 1-color_of_player_that_will_play_next);
    }

    // after a move, we need to udpate the parameters of the game, to tell if a piece useful for the castle has moved
    update_piece_movement_for_castle_in_log();

}


void undo_last_move() {

    // if there is no move in the log, we can't undo a move
    if (chess_log->actual_size == 0 || bitboards_log->actual_size == 0) {
        return;
    }

    // putting the pieces back on the board
    undo_move_on_board(chess_log->moves[chess_log->actual_size-1]);

    // if there has been a capture, we need to retire the piece that has been taken in the captured pieces and the score
    int piece_type = get_type_of_piece(get_to_square(chess_log->moves[chess_log->actual_size-1]->move_value));
    // if a piece has been taken
    if (piece_type != NOTHING) {
        // if the piece taken is a white piece
        if (piece_type >= PAWN_WHITE && piece_type <= KING_WHITE) {
            // we decrement the number of white captured pieces (it's as if the piece has been counted for the score and the captured pieces)
            captured_pieces_and_score->number_of_white_captured_pieces--;
        }
        // if the piece taken is a black piece
        else if (piece_type >= PAWN_BLACK && piece_type <= KING_BLACK) {
            // we decrement the number of black captured pieces (it's as if the piece has been counted for the score and the captured pieces)
            captured_pieces_and_score->number_of_black_captured_pieces--;
        }
    }
    // calculating the score again
    update_score();

    // we remove the last move from the log
    remove_last_move_from_log();
    remove_last_bitboards_from_log();
    // if there has been a castle, we need to undo the castle that has been done in the log parameters, it's done when we suppress the last element of the log

    // changing the player that is playing
    change_player_that_is_playing();

}


bool are_bitboards_equal(const bit_board* bitboards1, const bit_board* bitboards2) {

    for (int i=0; i<NUMBER_OF_BIBOARD; i++) {
        if (bitboards1[i] != bitboards2[i]) {
            return false;
        }
    }

    return true;

}


bool is_draw_forced_by_3_repetition_of_position_rule() {

    // if the actual size of the log is less than 3, we can't have a draw by 3 repetition of position
    if (bitboards_log->actual_size < 3) {
        return false;
    }

    // we need to look at each board we have gone through and see if the same position was repeated 3 times
    for (int i=0; i<bitboards_log->actual_size-2; i++) {
        for (int j=i+1; j<bitboards_log->actual_size-1; j++) {
            for (int k=j+1; k<bitboards_log->actual_size; k++) {
                if (are_bitboards_equal(bitboards_log->bitboards[i], bitboards_log->bitboards[j]) && are_bitboards_equal(bitboards_log->bitboards[j], bitboards_log->bitboards[k])) {
                    return true;
                }
            }
        }
    }

    // if the same position was repeated 3 times, then we return true
    return false;

}


bool is_draw_forced_by_50_moves_rule() {

    // if the actual size of the log is less than 100 (1 move for each player is a move for the rule)
    if (bitboards_log->actual_size < 100 || chess_log->actual_size < 100) {
        return false;
    }

    // if the last 50 moves have been made without any pawn move or any capture, then the game is a draw
    for (int i=bitboards_log->actual_size-100; i<bitboards_log->actual_size; i++) {
        if (chess_log->moves[i]->captured_piece_type != NOTHING || (bitboards_log->bitboards[i][PAWN_WHITE] & (1ULL << get_from_square(chess_log->moves[i]->move_value))) || (bitboards_log->bitboards[i][PAWN_BLACK] & (1ULL << get_from_square(chess_log->moves[i]->move_value)))) {
            return false;
        }
    }

    // if the last 50 moves have been made without any pawn move or any capture, then the game is a draw
    return true;

}


bool is_draw_forced_by_insuffisant_material() {

    // there is no draw if there still are pawns
    if (__builtin_popcountll(bitboards[PAWN_WHITE]) > 0 || __builtin_popcountll(bitboards[PAWN_BLACK]) > 0) {
        return false;
    }

    // there is no draw if there still are rooks or queens
    if (__builtin_popcountll(bitboards[ROOK_WHITE]) > 0 || __builtin_popcountll(bitboards[ROOK_BLACK]) > 0 || __builtin_popcountll(bitboards[QUEEN_WHITE]) > 0 || __builtin_popcountll(bitboards[QUEEN_BLACK]) > 0) {
        return false;
    }

    // Counting the number of minor pieces for each player
    // for the white player
    int nb_white_knights = __builtin_popcountll(bitboards[KNIGHT_WHITE]);
    int nb_white_bishops = __builtin_popcountll(bitboards[BISHOP_WHITE]);
    int nb_white_minor_pieces = nb_white_knights + nb_white_bishops;
    // for the black player
    int nb_black_knights = __builtin_popcountll(bitboards[KNIGHT_BLACK]);
    int nb_black_bishops = __builtin_popcountll(bitboards[BISHOP_BLACK]);
    int nb_black_minor_pieces = nb_black_knights + nb_black_bishops;
    // the total number of minor pieces
    int nb_minor_pieces = nb_white_minor_pieces + nb_black_minor_pieces;

    // a lone king vs king with not more than one minor piece is a draw
    if (nb_minor_pieces <= 1) {
        return true;
    }
    // bishop vs bishop of the same color is a draw
    if (nb_minor_pieces == 2 && nb_white_bishops == 1 && nb_black_bishops == 1) {

        bool bishop_white_on_white_square = false;
        int white_bishop_square = __builtin_ctzll(bitboards[BISHOP_WHITE]);
        if ((get_rank(white_bishop_square) + get_file(white_bishop_square)) % 2 == 0) {
            bishop_white_on_white_square = true;
        }

        bool bishop_black_on_white_square = false;
        int black_bishop_square = __builtin_ctzll(bitboards[BISHOP_BLACK]);
        if ((get_rank(black_bishop_square) + get_file(black_bishop_square)) % 2 == 0) {
            bishop_black_on_white_square = true;
        }

        return bishop_white_on_white_square == bishop_black_on_white_square;
    }

    // default return value, if no insuffisant material is found, the game is not a draw by insuffisant material
    // (the problem is too complex to fully implement it, so we just check some trivial cases)
    return false;

}


int is_draw_forced_by_rules() {

    // if the game is a draw by 3 repetition of position
    if (is_draw_forced_by_3_repetition_of_position_rule()) {
        return DRAW_BY_3_RULES;
    }

    // if the game is a draw by 50 moves without any pawn move or any capture
    if (is_draw_forced_by_50_moves_rule()) {
        return DRAW_BY_50_RULES;
    }

    // if the game is a draw by insufficient material
    if (is_draw_forced_by_insuffisant_material()) {
        return DRAW_BY_INSUFFICIENT_MATERIAL;
    }

    // here we don't consider the draw by insufficient material because it is too complex to implement and not really useful for the game
    return NO_DRAW;

}
