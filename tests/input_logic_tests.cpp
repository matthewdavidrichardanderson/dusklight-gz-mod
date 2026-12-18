#include "input_logic.hpp"
#include <cstdlib>
#include <iostream>
static void check(bool ok,const char* what){if(!ok){std::cerr<<what<<'\n';std::exit(1);}}
int main(){
 using namespace gz;
 check(comboTriggered(0x64,0,0x64),"Menu opens on first exact press");
 check(!comboTriggered(0x64,0x64,0x64),"Holding menu combo must not close it");
 check(!comboMatches(0x164,0x64),"An extra button must not trigger an overlapping combo");
 check(!comboMatches(0,0),"Zero disables a binding");
 check(comboTriggered(0x64,0x60,0x64),"Adding final button completes a combo");
 check(!comboReleased(0x62,0x62,0x22),"Both state combos stay disarmed while Right is held");
 check(!comboReleased(0x22,0x62,0x22),"Letting go of L alone must not re-arm the load combo");
 check(comboReleased(0x20,0x62,0x22),"Releasing Right with R still held re-arms for repeated loads");
 check(comboReleased(0x00,0x62,0x22),"Releasing everything re-arms");
 check(!comboReleased(0x60,0x60,0x20),"A binding made only of modifiers re-arms on full release");
 check(comboTriggered(0x64,0,0x64),"Released and pressed combo can retrigger");
 check(reloadReservesMenu(0x1060,0x1160),"L+R+Start must reserve reload before A is pressed");
 check(reloadReservesMenu(0x1160,0x1160),"Full reload must suppress the host menu");
 check(!reloadReservesMenu(0x1020,0x1160),"Ordinary R+Start must still open Dusklight");
 check(!reloadReservesMenu(0x1160,0),"Disabled reload binding must not reserve input");
 check(!reloadReservesMenu(0x1160,0x160),"Rebound reload without Start must not block Dusklight");
 check(!reloadReservesMenu(0x1060,0x1560)&&reloadReservesMenu(0x1460,0x1560),"Custom reload modifiers must be respected");
 FrameAdvance f;
 check(f.update(0x20,0x20),"First R press advances once");
 for(int i=2;i<30;i++)check(!f.update(0x20,0x20),"No repeat before the 30th held frame");
 check(f.update(0x20,0x20),"Upstream repeats from held frame 30");
 check(f.update(0x20,0x20),"Held repeat continues");
 check(!f.update(0,0x20),"Release stops repeat");
 check(f.update(0x120,0x20),"Upstream frame advance permits accompanying buttons");
 f.reset();
 check(!f.update(0x20,0x120),"Partial multibutton advance binding must not trigger");
 check(f.update(0x120,0x120),"Completing the advance binding triggers");
 f.reset();
 check(f.update(0x320,0x120),"Complete advance binding permits extra gameplay buttons");
 f.reset(0x21);
 check(!f.update(0x21,0x20),"Pausing must not immediately advance from the pause combo");
 check(!f.update(0x20,0),"Disabled frame-advance combo never advances");
 std::cout<<"Input transition and 30-frame repeat checks passed\n";
}
