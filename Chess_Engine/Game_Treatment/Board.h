#ifndef __BOARD_H__
#define __BOARD_H__


#include "../Useful/Constants.h"
#include "Log.h"
#include "Moves_Treatment.h"
#include "Settings.h"


/////////////////////////////////////////////////////////////////////////////////////
// Board summary
// This module is responsible for creating the bitboards, and the captured pieces and the score, as well as treating how the make_move and undo_function change the different structures for a human player
/**
 * Captured_Pieces_and_Score is a structure that represents the captured pieces and the score
 * 
 * A summary of the supported functions is given below:
 * 
 * define the bitboards
 * define the captured pieces and the score
 * 
 * create_captured_pieces_and_score : Function to create the structure that represents the captured pieces and the score
 * reset_captured_pieces_and_score : Function to reset the captured pieces and the score
 * destroy_captured_pieces_and_score : Function to free the memory of the captured pieces and the score
 * get_value_of_piece : Function to get the value of a piece
 * 
 * init_bitboards : Function to create the bitboards of the game 
 * reset_bitboards : Function to reset the bitboards of the game to the initial position
 * destroy_bitboards : Function to free the memory of the bitboards of the game
 * 
 * update_squares_from_bitboards : Function to fill the content of the squares from the bitboards
 * put_piece : Function to put a piece on an empty square
 * remove_piece : Function to remove the piece of a square
 * move_piece : Function to move a piece to an empty square
 * move_rook_during_castle : Function to make the move of the rook during a castle (that we know is happening)
 * undo_rook_move_during_castle : Function to put back the rook when a castle is undone
 * make_move : Function to make a move on the board (uses all the previous functions to make the move)
 * undo_move_on_board : Function to put the pieces back where they were before a move
 * 
 * update_score : Function to calculate the score and update it in the structure that represents the captured pieces and the score
 * update_captured_piece_and_score : Function to update the captured piece and the score
 * update_log : Function to update the log (after a move has been done we need to update the general information of the log)
 * update_log_and_captured_piece_and_score : Function to update the log and the captured piece and the score at once
 * 
 * update_castle_in_log : Function to update the castle in the log
 * update_piece_movement_for_castle_in_log : Function to update the piece movement for castle in the log
 * update_castle_state_in_log : Function to update the castle state in the log
 * 
 * undo_last_move : Function to undo the last move (update all the structures to the previous state)
 * 
 * are_bitboards_equal : Function to know if two chess positions are equal
 * is_draw_forced_by_3_repetition_of_position_rule : Function to know if a draw is forced by the 3 repetition of position rule (we can't have the same position 3 times during a game, if we have it's a draw)
 * is_draw_forced_by_50_moves_rule : Function to know if a draw is forced by the 50 moves rule (if we have 50 moves without any capture or pawn move, it's a draw)
 * is_draw_forced_by_insuffisant_material : Function to know if a draw is forced by insuffisant material
 * is_draw_forced_by_rules : Function to know if a draw is forced by any of the previous draw rules and return the type of the draw
**/
/////////////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////////////
// Structure that represents the captured pieces and the score
/////////////////////////////////////////////////////////////////////////////////////
typedef struct Captured_Pieces_and_Score {
    int max_number_of_pieces_per_color; // The maximum number of pieces that can be captured per color

    int* white_capture_pieces; // The pieces that have been captured by the black player
    int number_of_white_captured_pieces; // The number of pieces that have been captured by the black player

    int* black_capture_pieces; // The pieces that have been captured by the white player
    int number_of_black_captured_pieces; // The number of pieces that have been captured by the white player

    int players_that_is_winning; // The player that is winning White_Player, Black_Player (or Draw for 0 as score)
    int score; // The score of the player that is winning
} Captured_Pieces_and_Score;


/////////////////////////////////////////////////////////////////////////////////////
// Declares the bitboards as extern so they can be accessed in other files
/////////////////////////////////////////////////////////////////////////////////////
extern bit_board* bitboards;


/////////////////////////////////////////////////////////////////////////////////////
// The sum of the piece square tables of the knights, bishops, rooks and queens of each color, kept up to date by put_piece and remove_piece
// (the pawns and the kings aren't in it : their score also depends on the phase of the game, so it's calculated by the evaluation)
/////////////////////////////////////////////////////////////////////////////////////
extern int piece_square_scores[2]; // [color]


/////////////////////////////////////////////////////////////////////////////////////
// Declares the captured pieces and score as extern so they can be accessed in other files
/////////////////////////////////////////////////////////////////////////////////////
extern Captured_Pieces_and_Score* captured_pieces_and_score;


/////////////////////////////////////////////////////////////////////////////////////
// Function to create the structure that represents the captured pieces and the score
/////////////////////////////////////////////////////////////////////////////////////
void create_captured_pieces_and_score();


/////////////////////////////////////////////////////////////////////////////////////
// Function to reset the captured pieces and the score
/////////////////////////////////////////////////////////////////////////////////////
void reset_captured_pieces_and_score();


/////////////////////////////////////////////////////////////////////////////////////
// Function to free the memory of the captured pieces and the score
/////////////////////////////////////////////////////////////////////////////////////
void destroy_captured_pieces_and_score();


/////////////////////////////////////////////////////////////////////////////////////
// Function to get the value of a piece
/**
 * @param piece_type : the type of the piece (PAWN_WHITE, KNIGHT_WHITE, BISHOP_WHITE, ROOK_WHITE, QUEEN_WHITE, KING_WHITE, PAWN_BLACK, KNIGHT_BLACK, BISHOP_BLACK, ROOK_BLACK, QUEEN_BLACK, KING_BLACK, NOTHING)
 * @return the value of the piece
**/
/////////////////////////////////////////////////////////////////////////////////////
int get_value_of_piece(int piece_type);


/////////////////////////////////////////////////////////////////////////////////////
// Function to create the bitboards of the game
/////////////////////////////////////////////////////////////////////////////////////
void init_bitboards();


/////////////////////////////////////////////////////////////////////////////////////
// Function to reset the bitboards of the game to the initial position
/////////////////////////////////////////////////////////////////////////////////////
void reset_bitboards();


/////////////////////////////////////////////////////////////////////////////////////
// Function to free the memory of the bitboards of the game
/////////////////////////////////////////////////////////////////////////////////////
void destroy_bitboards();


/////////////////////////////////////////////////////////////////////////////////////
// Function to fill the content of the squares and the piece square scores from the bitboards
// (needed each time the bitboards are set directly, without put_piece and remove_piece)
/////////////////////////////////////////////////////////////////////////////////////
void update_squares_from_bitboards();


/////////////////////////////////////////////////////////////////////////////////////
// Function to put a piece on an empty square (every change of the board goes through it and remove_piece, so the bitboards and the content of the squares always agree)
/**
 * @param type_piece : the type of the piece (PAWN_WHITE, ..., KING_BLACK)
 * @param square : the square where the piece is put
**/
/////////////////////////////////////////////////////////////////////////////////////
void put_piece(int type_piece, int square);


/////////////////////////////////////////////////////////////////////////////////////
// Function to remove the piece of a square (nothing happens if the square is empty)
/**
 * @param square : the square of the piece
**/
/////////////////////////////////////////////////////////////////////////////////////
void remove_piece(int square);


/////////////////////////////////////////////////////////////////////////////////////
// Function to move a piece to an empty square
/**
 * @param from : the position of the piece that is moving
 * @param to : the position where the piece is moving
**/
/////////////////////////////////////////////////////////////////////////////////////
void move_piece(int from, int to);


/////////////////////////////////////////////////////////////////////////////////////
// Function to make the move of the rook during a castle (that we know is happening)
/**
 * @param from : the position of the king before the castle
 * @param to : the position of the king after the castle
**/
/////////////////////////////////////////////////////////////////////////////////////
void move_rook_during_castle(int from, int to);


/////////////////////////////////////////////////////////////////////////////////////
// Function to put back the rook when a castle is undone
/**
 * @param from : the position of the king before the castle
 * @param to : the position of the king after the castle
**/
/////////////////////////////////////////////////////////////////////////////////////
void undo_rook_move_during_castle(int from, int to);


/////////////////////////////////////////////////////////////////////////////////////
// Function to make a move on the board (uses all the previous functions to make the move), the promotion is dealt with by the caller
/**
 * @param from : the position of the piece that is moving
 * @param to : the position where the piece is moving
 * @param flag : the flag of the move
**/
/////////////////////////////////////////////////////////////////////////////////////
void make_move(int from, int to, int flag);


/////////////////////////////////////////////////////////////////////////////////////
// Function to put the pieces back where they were before a move (only the board : the log and the player that is playing are dealt with by the caller)
/**
 * @param last_move : the element of the log of the move to undo
**/
/////////////////////////////////////////////////////////////////////////////////////
void undo_move_on_board(const Log_Element* last_move);


/////////////////////////////////////////////////////////////////////////////////////
// Function to calculate the score and update it in the structure that represents the captured pieces and the score
/////////////////////////////////////////////////////////////////////////////////////
void update_score();


/////////////////////////////////////////////////////////////////////////////////////
// Function to update the captured piece and the score
/**
 * @param piece_taken_typen : the type of the piece that has been taken
**/
/////////////////////////////////////////////////////////////////////////////////////
void update_captured_piece_and_score(int piece_taken_typen);


/////////////////////////////////////////////////////////////////////////////////////
// Function to update the log (after a move has been done we need to update the general information of the log)
/**
 * @param move_value : the move that is going to be done (with the start square, the target square and the flags)
 * @param piece_taken_type : the type of the piece that has been taken
**/
/////////////////////////////////////////////////////////////////////////////////////
void update_log(move move_value, int piece_taken_type);


/////////////////////////////////////////////////////////////////////////////////////
// Function to update the log and the captured piece and the score at once
/**
 * @param move_value : the move that is going to be done (with the start square, the target square and the flags)
 * @param piece_taken_type : the type of the piece that has been taken
**/
/////////////////////////////////////////////////////////////////////////////////////
void update_log_and_captured_piece_and_score(move move_value, int piece_taken_type);


/////////////////////////////////////////////////////////////////////////////////////
// Function to update the castle in the log (after a castle has been done we need to update the general information of the log)
/**
 * @param from : the position of the piece that is moving
 * @param to : the position where the piece is moving
 * @param flag : the flag of the move
 * @param color_that_played_the_move : the color that played the move
**/
/////////////////////////////////////////////////////////////////////////////////////
void update_castle_in_log(int from, int to, int flag, int color_that_played_the_move);


/////////////////////////////////////////////////////////////////////////////////////
// Function to update the piece movement of some piece useful to know if we can castle
/////////////////////////////////////////////////////////////////////////////////////
void update_piece_movement_for_castle_in_log();


/////////////////////////////////////////////////////////////////////////////////////
// Function to update the castle state in the log
/**
 * @param log : the log of the game
 * @param bitboard_array : the bitboards of the game
 * @param nb_bitboards : the number of bitboards
 * @param from : the position of the piece that is moving
 * @param to : the position where the piece is moving
 * @param flag : the flag of the move
 * @param color_of_player_that_will_play_next : the color of the player that will play next
**/
/////////////////////////////////////////////////////////////////////////////////////
void update_castle_state_in_log(int from, int to, int flag, int color_of_player_that_will_play_next);


/////////////////////////////////////////////////////////////////////////////////////
// Function to undo the last move (update all the structures to the previous state)
/////////////////////////////////////////////////////////////////////////////////////
void undo_last_move();


/////////////////////////////////////////////////////////////////////////////////////
// Function to know if two chess positions are equal
/**
 * @param bitboards1 : the first bitboards
 * @param bitboards2 : the second bitboards
 * @return true if the two bitboards are equal, false otherwise
**/
/////////////////////////////////////////////////////////////////////////////////////
bool are_bitboards_equal(const bit_board* bitboards1, const bit_board* bitboards2);


/////////////////////////////////////////////////////////////////////////////////////
// Function to know if a draw is forced by the 3 repetition of position rule (we can't have the same position 3 times during a game, if we have it's a draw)
/**
 * @return true if a draw is forced by the 3 repetition of position rule, false otherwise
**/
/////////////////////////////////////////////////////////////////////////////////////
bool is_draw_forced_by_3_repetition_of_position_rule();


/////////////////////////////////////////////////////////////////////////////////////
// Function to know if a draw is forced by the 50 moves rule (if we have 50 moves without any capture or pawn move, it's a draw)
/**
 * @return true if a draw is forced by the 50 moves rule, false otherwise
**/
/////////////////////////////////////////////////////////////////////////////////////
bool is_draw_forced_by_50_moves_rule();


/////////////////////////////////////////////////////////////////////////////////////
// Function to know if a draw is forced by insuffisant material 
// (if we have only the two kings on the board, it's a draw for example)
// (the problem is too complex to fully implement it, so we just check some trivial cases)
/**
 * @return true if a draw is forced by insuffisant material, false otherwise
**/
/////////////////////////////////////////////////////////////////////////////////////
bool is_draw_forced_by_insuffisant_material();


/////////////////////////////////////////////////////////////////////////////////////
// Function to know if a draw is forced by any of the previous draw rules and return the type of the draw
/**
 * @return DRAW_BY_3_RULES if a draw is forced by the 3 repetition of position rule, DRAW_BY_50_RULES if a draw is forced by the 50 moves rule, NO_DRAW otherwise
**/
/////////////////////////////////////////////////////////////////////////////////////
int is_draw_forced_by_rules();


#endif /* __BOARD_H__ */