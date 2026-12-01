#include "dungeon_overworld_fps.h"
#include "dungeon_scene_type.h"
#include "dungeon_game_state.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_ptr.h"
#include "bn_regular_bg_map_cell_info.h"

#include "bn_sprite_items_bg.h"
#include "bn_sprite_items_knight.h"
#include "bn_sprite_items_menuarrow.h"
#include "bn_regular_bg_items_map.h"
#include "bn_regular_bg_items_fcieling1.h"
#include "bn_regular_bg_items_fcieling2.h"
#include "bn_regular_bg_items_f1.h"
#include "bn_regular_bg_items_f2.h"
#include "bn_regular_bg_items_f3.h"
#include "bn_regular_bg_items_f4.h"
#include "wall_test_assets.h"


#include "bn_log.h"
#include "movement.h"
#include "dummy_data.h"


static bn::point calculate_sprite_position(
  int x,
  int y,
  int map_dimensions_width,
  int map_dimensions_height
){
    bn::fixed player_sprite_x =
        bn::fixed(x * 8) -
        bn::fixed(map_dimensions_width * 4) + 
        bn::fixed(4);

    bn::fixed player_sprite_y =
        bn::fixed(y * 8) -
        bn::fixed(map_dimensions_height * 4) - 
        // this is just an offset just...wingin it!
        bn::fixed(2);

    return bn::point(player_sprite_x.integer(), player_sprite_y.integer());
}

const bn::regular_bg_item& test_wall_asset(int index)
{
  return *dungeon::wall_test_assets[index];
}

namespace dungeon
{

    OverworldFPS::OverworldFPS(
        dungeon::GameState& game_state,
        bn::sprite_text_generator& text_generator
    ) : Scene(),
        game_state_(game_state),
        text_generator_(text_generator),
        dialogue_menu_(text_generator),
        // TODO: fix pixels
        map_bg_(bn::regular_bg_items::fcieling1.create_bg(0, 0)),
        walls_bg_(bn::regular_bg_items::f1.create_bg(0, 0)),
        // player_sprite_(bn::sprite_items::knight.create_sprite(0, 0)),
        map_item_(bn::regular_bg_items::map.map_item()),
        valid_map_cell_(map_item_.cell(0, 0))
    {
    valid_tile_index_ =
        bn::regular_bg_map_cell_info(valid_map_cell_).tile_index();

    player_map_position_.set_x(game_state_.player.x);
    player_map_position_.set_y(game_state_.player.y);

    // player_sprite_.set_tiles(
    //   bn::sprite_items::knight.tiles_item(),
    //   game_state_.player.facing_dir);

    // player_sprite_.set_position(player_sprite_x, player_sprite_y);

    // map_bg_.set_position(0 - player_sprite_x, 0 - player_sprite_y);

    bn::point position = calculate_sprite_position(
      player_map_position_.x(),
      player_map_position_.y(),
      map_item_.dimensions().width(),
      map_item_.dimensions().height()
    );

    // bn::regular_bg_ptr test_var = test_wall_asset(1).create_bg(0, 0);
    // bn::regular_bg_ptr test_var1 = test_wall_asset(2).create_bg(0, 0);
    // bn::regular_bg_ptr test_var2 = test_wall_asset(3).create_bg(0, 0);
    // bn::regular_bg_ptr test_var3 = test_wall_asset(4).create_bg(0, 0);

    for(int i = 0; i < 100; ++i)
    {
      walls_bg_.set_item(test_wall_asset(i));
    }

    map_bg_.set_position(0, 40);
    walls_bg_.set_position(0, 40);


    }

    void OverworldFPS::change_tiles(){
      switch(floor_iteration % 4){
        case 0:
          walls_bg_.set_item(bn::regular_bg_items::f1);
          break;
        case 1:
          walls_bg_.set_item(bn::regular_bg_items::f2);
          break;
        case 2:
          walls_bg_.set_item(bn::regular_bg_items::f3);
          break;
        case 3:
          walls_bg_.set_item(bn::regular_bg_items::f4);
          break;
        default:
          walls_bg_.set_item(bn::regular_bg_items::f1);
      }
    }

    void OverworldFPS::change_floor(){
      if (flip_floor == 0) {
        map_bg_.set_item(bn::regular_bg_items::fcieling1);
        debug_logger(flip_floor);
      } else {
        map_bg_.set_item(bn::regular_bg_items::fcieling2);
        debug_logger(flip_floor);
      }
    }

    int OverworldFPS::increment_direction(int counter, int step)
    {
        int new_counter = counter + step;

        if (new_counter >= 4)
        {
            new_counter = 0;
        }
        else if (new_counter < 0)
        {
            new_counter = 3;
        }

        return new_counter;
    }

    coordinates OverworldFPS::genereate_new_playerdir(direction d, int movement)
    {
        coordinates new_movement;
        new_movement.x = 0;
        new_movement.y = 0;

        switch (d)
        {
        case direction::east:
            new_movement.x = movement;
            break;

        case direction::west:
            new_movement.x = -movement;
            break;

        case direction::north:
            new_movement.y = -movement;
            break;

        case direction::south:
            new_movement.y = movement;
            break;

        default:
            BN_LOG("FUCK YOUUUUU");
            break;
        }

        return new_movement;
    }

    void OverworldFPS::debug_logger(int x)
    {
        BN_LOG("Current Value of X:");
        BN_LOG(x);
        BN_LOG("Current Value of X:");

    }


    bn::optional<scene_type> OverworldFPS::update()
    {
        bn::point new_player_map_position = player_map_position_;

        if (bn::keypad::left_pressed())
        {
            game_state_.player.facing_dir =
                increment_direction(game_state_.player.facing_dir, 1);


            // player_sprite_.set_tiles(
            //     bn::sprite_items::knight.tiles_item(),
            //     game_state_.player.facing_dir);
        }
        else if (bn::keypad::right_pressed())
        {
            game_state_.player.facing_dir =
                increment_direction(game_state_.player.facing_dir, -1);


            // player_sprite_.set_tiles(
            //     bn::sprite_items::knight.tiles_item(),
            //     game_state_.player.facing_dir);
        }

        if (bn::keypad::up_pressed())
        {
            flip_floor = !flip_floor;
            floor_iteration ++;
            change_floor();
            change_tiles();
        }
        else if (bn::keypad::down_pressed())
        {
            flip_floor = !flip_floor;
            if(floor_iteration < 0){
              floor_iteration--;
              change_floor();
              change_tiles();
            }
        }
        if (bn::keypad::b_pressed()) {
            return dungeon::scene_type::MENU;
          for(int i = 0; i < 100; ++i)
          {
            walls_bg_.set_item(test_wall_asset(i));
          }
        }
        if(bn::keypad::a_pressed()){
          debug_logger(flip_floor);
        }
        return bn::nullopt;
    }

}
