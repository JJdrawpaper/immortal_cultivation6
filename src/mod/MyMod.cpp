#include "mod/MyMod.h"
#include <ll/api/event/EventBus.h>
#include <ll/api/event/player/PlayerJoinEvent.h>
#include <ll/api/command/CommandHandle.h>
#include <ll/api/command/CommandRegistrar.h>
#include <ll/api/command/runtime/RuntimeOverload.h>
#include <ll/api/mod/RegisterHelper.h>
#include <mc/nbt/CompoundTagVariant.h>
#include <mc/safety/RedactableString.h>
#include <mc/world/actor/player/Inventory.h>
#include <mc/world/actor/player/PlayerInventory.h>
#include <mc/world/item/ItemLockHelper.h>
#include <mc/world/item/ItemLockMode.h>
#include <mc/world/item/ItemStack.h>
#include <mc/world/item/VanillaItemNames.h>

namespace my_mod {

MyMod& MyMod::getInstance() {
    static MyMod instance;
    return instance;
}

bool MyMod::load() {
  
    return true;
}

bool MyMod::enable() {
    ll::command::CommandRegistrar::getInstance()
        .getOrCreateCommand("suicide", "Suicide")
        .overload()
        .execute([](CommandOrigin const& origin, CommandOutput& output) {
           
            if (auto* entity = static_cast<Player*>(origin.getEntity()); entity && entity->isPlayer()) {
              
                entity->kill();
                output.success("你杀死了你自己");
            } else {
              
                output.error("You must be a player to use this command");
            }
        });
         // Register player join event listener | 注册玩家进服事件监听
    mListener = ll::event::EventBus::getInstance().emplaceListener<ll::event::PlayerJoinEvent>(
        [](ll::event::PlayerJoinEvent& event) {
            // Get player inventory | 获取玩家背包
            auto& inventory = event.self().mInventory->mInventory;

            // Check if the player has a clock | 判断是否拥有钟
            // clang-format off
            auto has_clock = std::find_if(
                inventory->mItems->begin(),
                inventory->mItems->end(),
                [](ItemStack& item) {
                    // Check if the item type is a clock | 判断物品类型是否为钟
                    return item.getTypeName() == VanillaItemNames::Clock().getString();
                }
            ) != inventory->mItems->end();
            // clang-format on

            // Give a clock if the player does not have one | 没有则给予一个钟
            if (!has_clock) {
                // Construct an item object | 构造一个物品对象
                auto item = ItemStack(VanillaItemNames::Clock());

                // Edit NBT to give the clock enchantment glow, death does not drop, and item cannot be discarded tag | 编辑NBT给钟打上附魔光泽, 死亡不掉落, 以及物品不可丢弃标签
                item.mUserData = std::make_unique<CompoundTag>(CompoundTag{
                    {"ench",                    ListTag{}                                        },
                    {"minecraft:keep_on_death", true                                             },
                    {"minecraft:item_lock",     static_cast<uchar>(ItemLockMode::LockInInventory)}
                });

                // Set the item's Lore | 设置物品的Lore
                // clang-format off
                item.setCustomLore({
                    "§r§6The clock given by the system | 由系统给予的钟§r",
                    "§r§aRight-click to open the menu | 右键打开菜单§r"
                });
                // clang-format on

                // Set the item's name | 设置物品的名称
                auto name = Bedrock::Safety::RedactableString();
                name.set("§r§bSystem Clock | 系统时钟§r");
                item.setCustomName(name);

                // Give the player a clock | 给予玩家钟
                event.self().addAndRefresh(item);
            }
            
        }
    );

       // Register player join event listener | 注册玩家进服事件监听
    mListener = ll::event::EventBus::getInstance().emplaceListener<ll::event::PlayerJoinEvent>(
        [](ll::event::PlayerJoinEvent& event) {
            // Get player inventory | 获取玩家背包
            auto& inventory = event.self().mInventory->mInventory;

            // diamond if the player has a clock | 判断是否拥有钻石
            // clang-format off
            auto has_Diamond = std::find_if(
                inventory->mItems->begin(),
                inventory->mItems->end(),
                [](ItemStack& item) {
                    // diamond if the item type is a diamond | 判断物品类型是否为钻石
                    return item.getTypeName() == VanillaItemNames::Diamond().getString();
                }
            ) != inventory->mItems->end();
            // clang-format on

            // Give a diamond if the player does not have one | 没有则给予一个钻石
            if (!has_Diamond) {
                // Construct an item object | 构造一个物品对象
                auto item = ItemStack(VanillaItemNames::Diamond());

                // Edit NBT to give the clock enchantment glow, death does not drop, and item cannot be discarded tag | 编辑NBT给钟打上附魔光泽, 死亡不掉落, 以及物品不可丢弃标签
                item.mUserData = std::make_unique<CompoundTag>(CompoundTag{
                    {"ench",                    ListTag{}                                        },
                    {"minecraft:keep_on_death", false                                             },
                });

                // Set the item's Lore | 设置物品的Lore
                // clang-format off
                item.setCustomLore({
                    "§r§6画纸赠送的钻石",
                    "§r§a不用谢"
                });
                // clang-format on

                // Set the item's name | 设置物品的名称
                auto name = Bedrock::Safety::RedactableString();
                name.set("§r§b新手钻石");
                item.setCustomName(name);

                // Give the player a clock | 给予玩家钻石
                event.self().addAndRefresh(item);
            }
            
        }
    );

   
    return true;
}

bool MyMod::disable() {
    // Unregister player join event listener | 注销，玩家进服，事件监听
    ll::event::EventBus::getInstance().removeListener(mListener);
    return true;
}

} 

LL_REGISTER_MOD(my_mod::MyMod, my_mod::MyMod::getInstance());
