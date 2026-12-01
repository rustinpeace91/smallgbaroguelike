#ifndef DUNGEON_OVERWORLD_H
#define DUNGEON_OVERWORLD_H

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_ptr.h"
#include <bn_regular_bg_map_item.h>
#include "bn_sprite_text_generator.h"
#include "bn_regular_bg_map_cell_info.h"

#include "dungeon_scene.h"
#include "dungeon_scene_type.h"
#include "dungeon_game_state.h"
#include "dungeon_dialogue_menu.h"
#include <array>

namespace dungeon
{

    enum class direction
    {
        east = 0,
        north = 1,
        west = 2,
        south = 3
    };

    

    constexpr std::array<int, 4> playerAngles = {0, 90, 180, 270};

    struct coordinates
    {
        int x;
        int y;
    };

    class OverworldFPS : public Scene
    {
    public:
        OverworldFPS(
            dungeon::GameState& game_state,
            bn::sprite_text_generator& text_generator
        );
        bn::optional<scene_type> update() override;

    private:
        GameState& game_state_;        
        bn::sprite_text_generator& text_generator_;
        DungeonDialogueMenu dialogue_menu_;
        direction player_direction = direction::east;
        coordinates current_coordinates{0, 0};
        int player_dir_counter_ = 0;
        int valid_tile_index_ = 0;
        bool flip_floor = true;
        int floor_iteration = 0;

        bn::regular_bg_ptr map_bg_;
        bn::regular_bg_ptr walls_bg_;
        // bn::sprite_ptr player_sprite_;

        bn::point player_map_position_ = bn::point(16, 16);
        bn::regular_bg_map_item map_item_;
        bn::regular_bg_map_cell valid_map_cell_;

        int increment_direction(int counter, int step);
        coordinates genereate_new_playerdir(direction d, int movement);
        void change_tiles();
        void change_floor();
        void debug_logger(int x);
    };

}
#endif
