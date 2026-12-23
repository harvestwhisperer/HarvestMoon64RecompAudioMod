// Song-selection tables for the custom-music patch (custom_music.c).
//
// Per-map music cells + per-built-in-sequence remaps, keyed by the config_id of
// each mod.toml song setting
#include "seq_data.h"

static const MusicCell music_map_cells_0[] = { { 4, 0 }, { 4, 1 }, { 4, 2 }, { 4, 3 }, { 4, 4 }, { 4, 5 }, { 4, 6 } };
static const MusicCell music_map_cells_1[] = { { 40, 0 }, { 40, 1 }, { 40, 2 }, { 40, 3 }, { 40, 4 }, { 40, 5 }, { 40, 6 } };
static const MusicCell music_map_cells_2[] = { { 88, 0 }, { 88, 1 }, { 88, 2 }, { 88, 3 }, { 88, 4 }, { 88, 5 }, { 88, 6 } };
static const MusicCell music_map_cells_3[] = { { 91, 0 }, { 91, 1 }, { 91, 2 }, { 91, 3 }, { 91, 4 }, { 91, 5 }, { 91, 6 } };
static const MusicCell music_map_cells_4[] = { { 9, 0 }, { 9, 4 }, { 10, 1 }, { 10, 5 }, { 11, 2 }, { 11, 6 }, { 12, 3 } };
static const MusicCell music_map_cells_5[] = { { 33, 0 }, { 33, 1 }, { 33, 2 }, { 33, 3 }, { 33, 4 }, { 33, 5 }, { 33, 6 } };
static const MusicCell music_map_cells_6[] = { { 67, 0 }, { 67, 1 }, { 67, 2 }, { 67, 3 }, { 67, 4 }, { 67, 5 }, { 67, 6 } };
static const MusicCell music_map_cells_7[] = { { 51, 0 }, { 51, 1 }, { 51, 2 }, { 51, 3 }, { 51, 4 }, { 51, 5 }, { 51, 6 } };
static const MusicCell music_map_cells_8[] = { { 89, 0 }, { 89, 1 }, { 89, 2 }, { 89, 3 }, { 89, 4 }, { 89, 5 }, { 89, 6 } };
static const MusicCell music_map_cells_9[] = { { 34, 0 }, { 34, 1 }, { 34, 2 }, { 34, 3 }, { 34, 4 }, { 34, 5 }, { 34, 6 } };
static const MusicCell music_map_cells_10[] = { { 39, 0 }, { 39, 1 }, { 39, 2 }, { 39, 3 }, { 39, 4 }, { 39, 5 }, { 39, 6 } };
static const MusicCell music_map_cells_11[] = { { 82, 0 }, { 82, 4 }, { 83, 1 }, { 83, 5 }, { 84, 2 }, { 84, 6 }, { 85, 3 } };
static const MusicCell music_map_cells_12[] = { { 50, 0 }, { 50, 1 }, { 50, 2 }, { 50, 3 }, { 50, 4 }, { 50, 5 }, { 50, 6 } };
static const MusicCell music_map_cells_13[] = { { 86, 0 }, { 86, 1 }, { 86, 2 }, { 86, 3 }, { 86, 4 }, { 86, 5 }, { 86, 6 } };
static const MusicCell music_map_cells_14[] = { { 66, 0 }, { 66, 1 }, { 66, 2 }, { 66, 3 }, { 66, 4 }, { 66, 5 }, { 66, 6 } };
static const MusicCell music_map_cells_15[] = { { 87, 0 }, { 87, 1 }, { 87, 2 }, { 87, 3 }, { 87, 4 }, { 87, 5 }, { 87, 6 } };
static const MusicCell music_map_cells_16[] = { { 70, 0 }, { 70, 1 }, { 70, 2 }, { 70, 3 }, { 70, 4 }, { 70, 5 }, { 70, 6 } };
static const MusicCell music_map_cells_17[] = { { 90, 0 }, { 90, 1 }, { 90, 2 }, { 90, 3 }, { 90, 4 }, { 90, 5 }, { 90, 6 } };
static const MusicCell music_map_cells_18[] = { { 60, 0 }, { 60, 1 }, { 60, 2 }, { 60, 3 }, { 60, 4 }, { 60, 5 }, { 60, 6 } };
static const MusicCell music_map_cells_19[] = { { 61, 0 }, { 61, 1 }, { 61, 2 }, { 61, 3 }, { 61, 4 }, { 61, 5 }, { 61, 6 } };
static const MusicCell music_map_cells_20[] = { { 62, 0 }, { 62, 1 }, { 62, 2 }, { 62, 3 }, { 62, 4 }, { 62, 5 }, { 62, 6 } };
static const MusicCell music_map_cells_21[] = { { 58, 0 }, { 58, 1 }, { 58, 2 }, { 58, 3 }, { 58, 4 }, { 58, 5 }, { 58, 6 } };
static const MusicCell music_map_cells_22[] = { { 68, 0 }, { 68, 1 }, { 68, 2 }, { 68, 3 }, { 68, 4 }, { 68, 5 }, { 68, 6 } };
static const MusicCell music_map_cells_23[] = { { 69, 0 }, { 69, 1 }, { 69, 2 }, { 69, 3 }, { 69, 4 }, { 69, 5 }, { 69, 6 } };
static const MusicCell music_map_cells_24[] = { { 29, 0 }, { 29, 4 }, { 30, 1 }, { 30, 5 }, { 31, 2 }, { 31, 6 }, { 32, 3 } };
static const MusicCell music_map_cells_25[] = { { 17, 0 }, { 17, 4 }, { 18, 1 }, { 18, 5 }, { 19, 2 }, { 19, 6 }, { 20, 3 } };
static const MusicCell music_map_cells_26[] = { { 21, 0 }, { 21, 4 }, { 22, 1 }, { 22, 5 }, { 23, 2 }, { 23, 6 }, { 24, 3 } };
static const MusicCell music_map_cells_27[] = { { 35, 0 }, { 35, 4 }, { 36, 1 }, { 36, 5 }, { 37, 2 }, { 37, 6 }, { 38, 3 } };
static const MusicCell music_map_cells_28[] = { { 49, 0 }, { 49, 1 }, { 49, 2 }, { 49, 3 }, { 49, 4 }, { 49, 5 }, { 49, 6 } };
static const MusicCell music_map_cells_29[] = { { 64, 0 }, { 64, 1 }, { 64, 2 }, { 64, 3 }, { 64, 4 }, { 64, 5 }, { 64, 6 } };
static const MusicCell music_map_cells_30[] = { { 63, 0 }, { 63, 1 }, { 63, 2 }, { 63, 3 }, { 63, 4 }, { 63, 5 }, { 63, 6 } };
static const MusicCell music_map_cells_31[] = { { 13, 0 }, { 13, 4 }, { 14, 1 }, { 14, 5 }, { 15, 2 }, { 15, 6 }, { 16, 3 } };
static const MusicCell music_map_cells_32[] = { { 0, 0 }, { 0, 4 }, { 1, 1 }, { 1, 5 }, { 2, 2 }, { 2, 6 }, { 3, 3 } };
static const MusicCell music_map_cells_33[] = { { 5, 0 }, { 5, 1 }, { 5, 2 }, { 5, 3 }, { 5, 4 }, { 5, 5 }, { 5, 6 } };
static const MusicCell music_map_cells_34[] = { { 7, 0 }, { 7, 1 }, { 7, 2 }, { 7, 3 }, { 7, 4 }, { 7, 5 }, { 7, 6 } };
static const MusicCell music_map_cells_35[] = { { 6, 0 }, { 6, 1 }, { 6, 2 }, { 6, 3 }, { 6, 4 }, { 6, 5 }, { 6, 6 } };
static const MusicCell music_map_cells_36[] = { { 57, 0 }, { 57, 1 }, { 57, 2 }, { 57, 3 }, { 57, 4 }, { 57, 5 }, { 57, 6 } };
static const MusicCell music_map_cells_37[] = { { 78, 0 }, { 78, 4 }, { 79, 1 }, { 79, 5 }, { 80, 2 }, { 80, 6 }, { 81, 3 } };
static const MusicCell music_map_cells_38[] = { { 52, 0 }, { 52, 1 }, { 52, 2 }, { 52, 3 }, { 52, 4 }, { 52, 5 }, { 52, 6 } };
static const MusicCell music_map_cells_39[] = { { 53, 0 }, { 53, 4 }, { 54, 1 }, { 54, 5 }, { 55, 2 }, { 55, 6 }, { 56, 3 } };
static const MusicCell music_map_cells_40[] = { { 59, 0 }, { 59, 1 }, { 59, 2 }, { 59, 3 }, { 59, 4 }, { 59, 5 }, { 59, 6 } };
static const MusicCell music_map_cells_41[] = { { 25, 0 }, { 25, 4 }, { 26, 1 }, { 26, 5 }, { 27, 2 }, { 27, 6 }, { 28, 3 } };
static const MusicCell music_map_cells_42[] = { { 41, 0 }, { 41, 4 }, { 42, 1 }, { 42, 5 }, { 43, 2 }, { 43, 6 }, { 44, 3 } };
static const MusicCell music_map_cells_43[] = { { 45, 0 }, { 45, 4 }, { 46, 1 }, { 46, 5 }, { 47, 2 }, { 47, 6 }, { 48, 3 } };
static const MusicCell music_map_cells_44[] = { { 71, 0 }, { 71, 4 }, { 72, 1 }, { 72, 5 }, { 73, 2 }, { 73, 6 }, { 74, 3 } };
static const MusicCell music_map_cells_45[] = { { 76, 0 }, { 76, 1 }, { 76, 2 }, { 76, 3 }, { 76, 4 }, { 76, 5 }, { 76, 6 } };
static const MusicCell music_map_cells_46[] = { { 77, 0 }, { 77, 1 }, { 77, 2 }, { 77, 3 }, { 77, 4 }, { 77, 5 }, { 77, 6 } };
static const MusicCell music_map_cells_47[] = { { 75, 0 }, { 75, 1 }, { 75, 2 }, { 75, 3 }, { 75, 4 }, { 75, 5 }, { 75, 6 } };

const MusicMapChoice gMusicMapChoices[] = {
    { "map_ann_room", music_map_cells_0, 7 },
    { "map_bakery", music_map_cells_1, 7 },
    { "map_barn", music_map_cells_2, 7 },
    { "map_bathroom", music_map_cells_3, 7 },
    { "map_beach", music_map_cells_4, 7 },
    { "map_carpenter_hut", music_map_cells_5, 7 },
    { "map_cave", music_map_cells_6, 7 },
    { "map_church", music_map_cells_7, 7 },
    { "map_coop", music_map_cells_8, 7 },
    { "map_dumpling_house", music_map_cells_9, 7 },
    { "map_elli_room", music_map_cells_10, 7 },
    { "map_farm", music_map_cells_11, 7 },
    { "map_flower_shop", music_map_cells_12, 7 },
    { "map_greenhouse", music_map_cells_13, 7 },
    { "map_harvest_sprite_cave", music_map_cells_14, 7 },
    { "map_house", music_map_cells_15, 7 },
    { "map_karen_room", music_map_cells_16, 7 },
    { "map_kitchen", music_map_cells_17, 7 },
    { "map_library", music_map_cells_18, 7 },
    { "map_maria_room", music_map_cells_19, 7 },
    { "map_mayor_house", music_map_cells_20, 7 },
    { "map_midwife_house", music_map_cells_21, 7 },
    { "map_mine", music_map_cells_22, 7 },
    { "map_mine_2", music_map_cells_23, 7 },
    { "map_moon_mountain", music_map_cells_24, 7 },
    { "map_mountain_1", music_map_cells_25, 7 },
    { "map_mountain_2", music_map_cells_26, 7 },
    { "map_pond", music_map_cells_27, 7 },
    { "map_popuri_room", music_map_cells_28, 7 },
    { "map_potion_shop", music_map_cells_29, 7 },
    { "map_potion_shop_bedroom", music_map_cells_30, 7 },
    { "map_race_track", music_map_cells_31, 7 },
    { "map_ranch", music_map_cells_32, 7 },
    { "map_ranch_barn", music_map_cells_33, 7 },
    { "map_ranch_house", music_map_cells_34, 7 },
    { "map_ranch_store", music_map_cells_35, 7 },
    { "map_rick_store", music_map_cells_36, 7 },
    { "map_road", music_map_cells_37, 7 },
    { "map_souvenir_shop", music_map_cells_38, 7 },
    { "map_square", music_map_cells_39, 7 },
    { "map_tavern", music_map_cells_40, 7 },
    { "map_top_of_mountain_1", music_map_cells_41, 7 },
    { "map_village_1", music_map_cells_42, 7 },
    { "map_village_2", music_map_cells_43, 7 },
    { "map_vineyard", music_map_cells_44, 7 },
    { "map_vineyard_cellar", music_map_cells_45, 7 },
    { "map_vineyard_cellar_basement", music_map_cells_46, 7 },
    { "map_vineyard_house", music_map_cells_47, 7 },
};

const unsigned int gMusicMapChoiceCount = 48;

const MusicSeqChoice gMusicSeqChoices[] = {
    { "seq_opening", 0 },
    { "seq_title_theme", 1 },
    { "seq_sports_festival", 2 },
    { "seq_goodbye", 3 },
    { "seq_spring_theme", 4 },
    { "seq_summer_theme", 5 },
    { "seq_autumn_theme", 6 },
    { "seq_winter_theme", 7 },
    { "seq_naming_screen_theme", 8 },
    { "seq_festival_theme", 9 },
    { "seq_sports_festival_theme_2", 10 },
    { "seq_spirit_festival_theme", 11 },
    { "seq_dog_race_theme", 12 },
    { "seq_racing_festival_theme", 13 },
    { "seq_festival_dance_theme", 14 },
    { "seq_mountain_theme", 15 },
    { "seq_village_theme", 16 },
    { "seq_pond_theme", 17 },
    { "seq_church_theme", 18 },
    { "seq_tavern_theme", 19 },
    { "seq_wedding_theme", 20 },
    { "seq_new_year_sunrise_theme", 21 },
    { "seq_credits_theme", 22 },
    { "seq_broken_music_box_theme", 23 },
    { "seq_music_box_theme", 24 },
    { "seq_flute_performance", 25 },
    { "seq_organ_performance", 26 },
    { "seq_ocarina_performance", 27 },
    { "seq_sleigh_bells", 28 },
    { "seq_bad_ending_theme", 29 },
    { "seq_vocal_performance", 30 },
    { "seq_ensemble_performance", 31 },
    { "seq_drum_performance", 32 },
    { "seq_typhoon_ambience_1", 33 },
    { "seq_typhoon_ambience_2", 34 },
    { "seq_night_ambience_spring", 35 },
    { "seq_night_ambience_summer", 36 },
    { "seq_night_ambience_autumn", 37 },
    { "seq_starry_night_festival_theme", 38 },
    { "seq_beach_ambience_1", 39 },
    { "seq_beach_ambience_2", 40 },
};

const unsigned int gMusicSeqChoiceCount = 41;
