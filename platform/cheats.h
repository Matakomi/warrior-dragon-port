/* The cheat menu's switches. They last until the game is closed and are never
   saved, so nobody finds them on by surprise. */
enum { CHEAT_HP, CHEAT_KILL, CHEAT_GOLD, CHEAT_WALLS, CHEAT_LIGHT, CHEAT_NO_FIGHTS,
       CHEAT_XP, CHEAT_COUNT };

int Port_Cheat(int which);
