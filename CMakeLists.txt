cmake_minimum_required(VERSION 3.10)

project(GameText VERSION 1.0)
enable_testing()

link_directories(${CMAKE_SOURCE_DIR})

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED True)
set(CMAKE_C_FLAGS "-std=c99 -g -Wall")
include(CTest)

add_executable(game_text game_text.c)

add_executable(game_test_yomounier game_test_yomounier.c)
add_executable(game_test_jselmani game_test_jselmani.c)
add_executable(game_test_jpaulhiac game_test_jpaulhiac.c)
add_executable(game_test_v2 game_test_v2.c)

add_test(test_yomounier_dummy ./game_test_yomounier dummy)
add_test(test_yomounier_new ./game_test_yomounier new)
add_test(test_yomounier_copy ./game_test_yomounier copy)
add_test(test_yomounier_delete ./game_test_yomounier delete)
add_test(test_yomounier_get_shape ./game_test_yomounier get_shape)
add_test(test_yomounier_get_orientation ./game_test_yomounier get_orientation)
add_test(test_yomounier_play_move ./game_test_yomounier play_move)
add_test(test_yomounier_game_default ./game_test_yomounier game_default)

add_test(test_jselmani_dummy ./game_test_jselmani dummy)
add_test(test_jselmani_game_print ./game_test_jselmani game_print)
add_test(test_jselmani_default_solution ./game_test_jselmani default_solution)
add_test(test_jselmani_shuffle_orientation ./game_test_jselmani shuffle_orientation)
add_test(test_jselmani_reset_orientation ./game_test_jselmani reset_orientation)
add_test(test_jselmani_set_piece_orientation ./game_test_jselmani set_piece_orientation)
add_test(test_jselmani_set_piece_shape ./game_test_jselmani set_piece_shape)
add_test(test_jselmani_get_ajacent_square ./game_test_jselmani get_ajacent_square)

add_test(test_jpaulhiac_dummy ./game_test_jpaulhiac dummy)
add_test(test_jpaulhiac_new_empty ./game_test_jpaulhiac new_empty)
add_test(test_jpaulhiac_equal ./game_test_jpaulhiac equal)
add_test(test_jpaulhiac_won ./game_test_jpaulhiac won)
add_test(test_jpaulhiac_has_half_edge ./game_test_jpaulhiac has_half_edge)
add_test(test_jpaulhiac_is_well_paired ./game_test_jpaulhiac is_well_paired)
add_test(test_jpaulhiac_is_connected ./game_test_jpaulhiac is_connected)
add_test(test_jpaulhiac_check_edge ./game_test_jpaulhiac check_edge)

add_test(test_game_new_ext ./game_test_v2 game_new_ext)
add_test(test_game_new_empty_ext ./game_test_v2 game_new_empty_ext)
add_test(test_nb_rows ./game_test_v2 nb_rows)
add_test(test_nb_cols ./game_test_v2 nb_cols)
add_test(test_is_wrapping ./game_test_v2 is_wrapping)
add_test(test_game_undo ./game_test_v2 game_undo)
add_test(test_game_redo ./game_test_v2 game_redo)
add_test(test_game_load ./game_test_v2 game_load)
add_test(test_game_save ./game_test_v2 game_save)

target_link_libraries(game_text PRIVATE game)

target_link_libraries(game_test_yomounier game)
target_link_libraries(game_test_jpaulhiac game)
target_link_libraries(game_test_jselmani game)
target_link_libraries(game_test_v2 game)

add_library(game queue.c game.c game_aux.c game_ext.c game_tools.c)