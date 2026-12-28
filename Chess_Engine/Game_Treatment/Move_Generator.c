#include "Move_Generator.h"


bool are_they_possible_moves() {

    // no need to have a great move generation algorithm, because it's not a function that is called during the AI search


    // going through all the from and to index to check if there is a possible move
    for (int from_index = 0; from_index < NUMBER_SQUARES; from_index++) {

        // if there is not a piece of the color that is playing on from_index, we don't need to check the possible moves
        if (!(bitboards[WHITE_PIECES] & (1ULL << from_index)) && game_settings->color_of_player_that_is_playing == WHITE) {
            continue;
        }
        if (!(bitboards[BLACK_PIECES] & (1ULL << from_index)) && game_settings->color_of_player_that_is_playing == BLACK) {
            continue;
        }

        for (int to_index = 0; to_index < NUMBER_SQUARES; to_index++) {

            // if there is a piece of the same color at the to_index, we don't need to check the possible moves
            if ((bitboards[WHITE_PIECES] & (1ULL << to_index)) && game_settings->color_of_player_that_is_playing == WHITE) {
                continue;
            }
            if ((bitboards[BLACK_PIECES] & (1ULL << to_index)) && game_settings->color_of_player_that_is_playing == BLACK) {
                continue;
            }
            
            // function to be able to get the flag, since those are different and doesn't interfere with one another, having one allows us to skip the others 
            // we look for the less time costly flag first
            int flag = No_Flag;
            int piece_taken_type = NOTHING;
            if (is_promotion_possible(game_settings->color_of_player_that_is_playing, bitboards, from_index, to_index)) {
                // there is no need to handle the promotion flag here since having a queen instead of a pawn doens't change the check state of our king
            }
            else if (has_pawn_moved_two_squares(game_settings->color_of_player_that_is_playing, bitboards, from_index, to_index)) {
                flag = Pawn_Two_Up_Flag;
            }
            else if (is_en_passant_possible(game_settings->color_of_player_that_is_playing, bitboards, from_index, to_index, chess_log)) {
                flag = En_Passant_Flag;
                piece_taken_type = get_type_of_piece(to_index);
            }
            else if (is_castle_possible(game_settings->color_of_player_that_is_playing, bitboards, from_index, to_index, chess_log)) {
                flag = Castle_Flag;
            }
            // if the move is a capture, we need to know if it's a capture, to play the sound of the capture (not needed when we will consider the AI move as a useful part)
            if (will_capture(game_settings->color_of_player_that_is_playing, bitboards, to_index)) {
                piece_taken_type = get_type_of_piece(to_index);
            }

            // looking if the move is legal and getting the type of piece that will be moved
            int type_move_legal_attacking = is_legal_move(game_settings->color_of_player_that_is_playing, bitboards, from_index, to_index, flag);
            if (type_move_legal_attacking != NOTHING) {
                
                // adding into a move value the information of the move                    
                int move_value = get_move_value(from_index, to_index, flag);

                // udpate the first part of the log
                update_log(move_value, piece_taken_type);

                // all put in a make move function 
                make_move(from_index, to_index, flag);

                // updating the log with all the castle related information
                update_castle_state_in_log(from_index, to_index, flag, 1-game_settings->color_of_player_that_is_playing);

                // changing the player that is playing for the next turn if the move was done
                change_player_that_is_playing();

                // but also get the check state after the move for the previous player to see if the move was legal after all
                // because looking for a legal move don't assure us that we were not in check after the move
                // a checkmate is not looked for here, it's done every time a graphic need to be showed
                int check_state_after_move = is_check(1-game_settings->color_of_player_that_is_playing, bitboards);
                // undo the last move made
                undo_last_move_AI();
                // if the player is not in check after the move, then there is a possible move
                if (check_state_after_move == NO_CHECK && get_king_index(bitboards, 1-game_settings->color_of_player_that_is_playing) != -1) {
                    return true;
                }
                // otherwise, we need to continue the loop to check
            
            }

        }
    }
    
    // if there is no possible move, return false
    return false;

}


int get_check_state(int color) {

    // getting if there is a possible move for the player that is playing
    bool is_there_a_possible_move = are_they_possible_moves();
    // getting if the player that is playing is in check
    int check_state = is_check(color, bitboards);

    // if the king is not checked
    if (check_state == NO_CHECK) {
        // if no move is possible on the board for the given color, then it's a stalemate (DRAW)
        if (is_there_a_possible_move == false) {
            return STALEMATE;
        }
        // if there is a possible move for the player that is playing, then it's game on
        else if (is_there_a_possible_move == true) {
            return NO_CHECK;
        }
    }
    // if the king is checked
    else if (check_state == CHECK) {
       // if no move is possible on the board for the given color, then it's a checkmate (WIN)
        if (is_there_a_possible_move == false) {
            return CHECK_MATE;
        }
        // if there is a possible move for the player that is playing, then it's a check and it's game on
        else if (is_there_a_possible_move == true) {
            return CHECK;
        }
    }

    // default return
    return NO_CHECK;
    
}


int get_game_result(int color) {

    // getting if there is a possible move for the player that is playing
    bool is_there_a_possible_move = are_they_possible_moves();
    // getting if the player that is playing is in check
    int check_state = is_check(color, bitboards);
   
    // if the king is not checked and no move is possible on the board for the given color, then it's a stalemate (DRAW)
    if (check_state == NO_CHECK && is_there_a_possible_move == false) {
        return 0;
    }
    // if no move is possible on the board for the given color, then it's a checkmate (WIN)
    if (check_state == CHECK && is_there_a_possible_move == false) {
        if (game_settings->color_of_player_that_is_playing == color) {
            return -1;
        }
        else {
            return 1;
        }
    }

    // check if the draw if forced by the rules
    int draw_type = is_draw_forced_by_rules();
    if (draw_type == DRAW_BY_3_RULES) {
        return 0;
    }
    else if (draw_type == DRAW_BY_50_RULES) {
        return 0;
    }
    else if (draw_type == DRAW_BY_INSUFFICIENT_MATERIAL) {
        return 0;
    }

    // default return
    return 2;
    
}


int is_game_over(int color) {

    int res = get_game_result(color);
    return (res == 2) ? 0 : 1;

}


// the AI only looks at the promotions to a queen, but all the legal moves are needed to check the move generation (perft)
bool are_under_promotions_generated = false;


// Function to know if the king would be attacked after an en passant
// it's looked at apart from the other moves, because two pawns leave their squares at the same time : it can uncover the king on a rank
static bool is_king_safe_after_en_passant(int color, int king_index, int from_index, int to_index) {

    int captured_index = (color == WHITE) ? to_index-8 : to_index+8;
    bit_board captured_pawn = 1ULL << captured_index;
    bit_board all_pieces = ((bitboards[WHITE_PIECES] | bitboards[BLACK_PIECES]) & ~captured_pawn & ~(1ULL << from_index)) | (1ULL << to_index);
    return (get_attackers_of_square(color, king_index, all_pieces) & ~captured_pawn) == 0;

}


// Function to generate the legal moves of the player (or only the ones that capture a piece)
// the checks and the pinned pieces are looked at once for the position, so the moves don't have to be played to know if they are legal
static int generate_legal_moves(move* valid_moves, bool is_captures_only) {

    int nb_moves = 0;
    int color = game_settings->color_of_player_that_is_playing;
    bit_board own_pieces = (color == WHITE) ? bitboards[WHITE_PIECES] : bitboards[BLACK_PIECES];
    bit_board opponent_pieces = (color == WHITE) ? bitboards[BLACK_PIECES] : bitboards[WHITE_PIECES];
    bit_board all_pieces = own_pieces | opponent_pieces;
    // if there is no king, no move is legal
    int king_index = get_king_index(bitboards, color);
    if (king_index == -1) {
        return 0;
    }

    // the squares where the king can go or capture : it must not stay in the line of a piece that attacks it, so it's taken off the board to look at them
    bit_board pieces_without_king = all_pieces & ~(1ULL << king_index);

    // the squares where the other pieces can go : everywhere without a check, only between the king and the piece that attacks it (or on this piece) with one check
    bit_board allowed_squares = is_captures_only ? opponent_pieces : ~own_pieces;
    bit_board king_allowed_squares = allowed_squares;
    bit_board checking_pieces = get_attackers_of_square(color, king_index, all_pieces);
    if (checking_pieces) {
        // with two checks at the same time, only the king can move
        bool is_double_check = (checking_pieces & (checking_pieces - 1)) != 0;
        allowed_squares &= is_double_check ? Empty_Bitboard_mask : (checking_pieces | squares_between[king_index][__builtin_ctzll(checking_pieces)]);
    }

    // the pinned pieces : alone between the king and a rook, a bishop or a queen of the opponent, they can only move on this line
    bit_board pinned_pieces = Empty_Bitboard_mask;
    bit_board pin_lines[NUMBER_SQUARES]; // only filled for the squares of the pinned pieces
    bit_board opponent_rooks_and_queens = (color == WHITE) ? (bitboards[ROOK_BLACK] | bitboards[QUEEN_BLACK]) : (bitboards[ROOK_WHITE] | bitboards[QUEEN_WHITE]);
    bit_board opponent_bishops_and_queens = (color == WHITE) ? (bitboards[BISHOP_BLACK] | bitboards[QUEEN_BLACK]) : (bitboards[BISHOP_WHITE] | bitboards[QUEEN_WHITE]);
    bit_board pinning_pieces = (precomputed_rook_attacks[king_index] & opponent_rooks_and_queens) | (precomputed_bishop_attacks[king_index] & opponent_bishops_and_queens);
    while (pinning_pieces) {
        int pinning_index = __builtin_ctzll(pinning_pieces);
        pinning_pieces &= pinning_pieces - 1;
        bit_board line = squares_between[king_index][pinning_index];
        bit_board pieces_on_line = line & all_pieces;
        // exactly one piece on the line, and it's ours
        if (pieces_on_line && (pieces_on_line & (pieces_on_line - 1)) == 0 && (pieces_on_line & own_pieces)) {
            pinned_pieces |= pieces_on_line;
            pin_lines[__builtin_ctzll(pieces_on_line)] = line | (1ULL << pinning_index);
        }
    }

    // an en passant is only possible right after a pawn of the opponent moved two squares, so we look at it once for all the pieces
    bool is_en_passant_to_look_at = (chess_log->actual_size > 0 && get_flag(chess_log->moves[chess_log->actual_size-1]->move_value) == Pawn_Two_Up_Flag);

    // going through all the pieces of the player
    bit_board pieces_to_move = own_pieces;
    while (pieces_to_move) {
        int from_index = __builtin_ctzll(pieces_to_move);
        pieces_to_move &= pieces_to_move - 1;
        int type_of_piece = get_type_of_piece(from_index);

        // the king : each square where it could go must not be attacked
        if (type_of_piece == KING_WHITE || type_of_piece == KING_BLACK) {
            if (!is_captures_only) {
                // everything is checked in the is_castle_possible function, the long castle first
                int castle_squares[2] = {from_index-2, from_index+2};
                for (int i = 0; i < 2; i++) {
                    if (is_castle_possible(color, bitboards, from_index, castle_squares[i], chess_log)) {
                        valid_moves[nb_moves++] = get_move_value(from_index, castle_squares[i], Castle_Flag);
                    }
                }
            }
            bit_board king_moves = precomputed_king_attacks[from_index] & king_allowed_squares;
            while (king_moves) {
                int to_index = __builtin_ctzll(king_moves);
                king_moves &= king_moves - 1;
                if (get_attackers_of_square(color, to_index, pieces_without_king) == 0) {
                    valid_moves[nb_moves++] = get_move_value(from_index, to_index, No_Flag);
                }
            }
            continue;
        }

        // where this piece can go without leaving the king attacked
        bit_board piece_allowed_squares = allowed_squares;
        if (pinned_pieces & (1ULL << from_index)) {
            piece_allowed_squares &= pin_lines[from_index];
        }

        // the pawns
        if (type_of_piece == PAWN_WHITE || type_of_piece == PAWN_BLACK) {
            if (is_en_passant_to_look_at) {
                // the en passant to the left, then to the right
                int en_passant_squares[2] = {(color == WHITE) ? from_index+7 : from_index-9, (color == WHITE) ? from_index+9 : from_index-7};
                for (int i = 0; i < 2; i++) {
                    if (is_en_passant_possible(color, bitboards, from_index, en_passant_squares[i], chess_log) && is_king_safe_after_en_passant(color, king_index, from_index, en_passant_squares[i])) {
                        valid_moves[nb_moves++] = get_move_value(from_index, en_passant_squares[i], En_Passant_Flag);
                    }
                }
            }
            bit_board pawn_moves = calculate_pawn_moves_with_blockers(from_index, color, all_pieces) & piece_allowed_squares;
            while (pawn_moves) {
                int to_index = __builtin_ctzll(pawn_moves);
                pawn_moves &= pawn_moves - 1;
                int to_rank = get_rank(to_index);
                if (to_rank == 0 || to_rank == 7) {
                    valid_moves[nb_moves++] = get_move_value(from_index, to_index, Promote_To_Queen_Flag);
                    if (are_under_promotions_generated) {
                        valid_moves[nb_moves++] = get_move_value(from_index, to_index, Promote_To_Rook_Flag);
                        valid_moves[nb_moves++] = get_move_value(from_index, to_index, Promote_To_Bishop_Flag);
                        valid_moves[nb_moves++] = get_move_value(from_index, to_index, Promote_To_Knight_Flag);
                    }
                }
                else {
                    bool is_two_up = (to_index - from_index == 16 || from_index - to_index == 16);
                    valid_moves[nb_moves++] = get_move_value(from_index, to_index, is_two_up ? Pawn_Two_Up_Flag : No_Flag);
                }
            }
            continue;
        }

        // the other pieces, the queen moves like a rook then like a bishop
        bit_board piece_moves[2] = {Empty_Bitboard_mask, Empty_Bitboard_mask};
        switch (type_of_piece) {
            case KNIGHT_WHITE: case KNIGHT_BLACK:
                piece_moves[0] = precomputed_knight_attacks[from_index];
                break;
            case ROOK_WHITE: case ROOK_BLACK:
                piece_moves[0] = calculate_rook_attacks_with_blockers(from_index, all_pieces);
                break;
            case BISHOP_WHITE: case BISHOP_BLACK:
                piece_moves[0] = calculate_bishop_attacks_with_blockers(from_index, all_pieces);
                break;
            default:
                piece_moves[0] = calculate_rook_attacks_with_blockers(from_index, all_pieces);
                piece_moves[1] = calculate_bishop_attacks_with_blockers(from_index, all_pieces);
                break;
        }
        for (int i = 0; i < 2; i++) {
            bit_board moves_left = piece_moves[i] & piece_allowed_squares;
            while (moves_left) {
                int to_index = __builtin_ctzll(moves_left);
                moves_left &= moves_left - 1;
                valid_moves[nb_moves++] = get_move_value(from_index, to_index, No_Flag);
            }
        }
    }

    return nb_moves;

}


int generate_all_possible_moves(move* valid_moves) {

    return generate_legal_moves(valid_moves, false);

}


int generate_all_possible_moves_that_capture(move* valid_moves) {

    return generate_legal_moves(valid_moves, true);

}


void make_move_AI(move move_value) {

    // getting the from and to index of the move as well as the flag
    int from_index = get_from_square(move_value);
    int to_index = get_to_square(move_value);
    int flag = get_flag(move_value);
    // the promotion can be to a queen (the only one chosen by the AI), but also to a rook, a bishop or a knight when the move comes from the opponent
    bool is_pawn_promotion_happening = is_promotion_flag(flag);

    // getting the type of the captured piece (wether by an en passant or a normal capture)
    int piece_taken_type = NOTHING;
    if (flag == En_Passant_Flag) {
        piece_taken_type = get_type_of_piece((game_settings->color_of_player_that_is_playing == WHITE) ? to_index-8 : to_index+8);
    }
    if (will_capture(game_settings->color_of_player_that_is_playing, bitboards, to_index)) {
        piece_taken_type = get_type_of_piece(to_index);
    }

    // udpate the first part of the log and the captured piece and score 
    update_log(move_value, piece_taken_type);
    // all put in a make move function
    make_move(from_index, to_index, flag);
    if (is_pawn_promotion_happening) {
        // the pawn is replaced by the piece chosen in the flag of the move (the AI itself always promotes to a queen)
        remove_piece(to_index);
        put_piece(get_type_of_promoted_piece(flag, game_settings->color_of_player_that_is_playing), to_index);
    }
    // updating the log with all the castle related information
    update_castle_state_in_log(from_index, to_index, flag, 1-game_settings->color_of_player_that_is_playing);
    // changing the player that is playing for the next turn if the move was done
    change_player_that_is_playing();
                    
}


void undo_last_move_AI() {

    // if there is no move in the log, we can't undo a move
    if (chess_log->actual_size == 0) {
        return;
    }

    // putting the pieces back on the board
    undo_move_on_board(chess_log->moves[chess_log->actual_size-1]);

    // we remove the last move from the log
    remove_last_move_from_log();
    // if there has been a castle, we need to undo the castle that has been done in the log parameters, it's done when we suppress the last element of the log

    // changing the player that is playing
    change_player_that_is_playing();

}
