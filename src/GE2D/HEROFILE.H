// port: how the hero is written to a save.  The first ten slots of the bag
// stay where the original game had them; the others follow, after a mark, so
// that older saves still load and the file keeps its shape.

#define FILEITEMS   10
#define BAGMARK     0x32474142UL    // "BAG2"

typedef struct {
    BODY    Body;
    uint16  Experience;
    uint16  HitPoints;
    uint8   Weapon;
    uint8   Armor;
    uint8   Shield;
    uint8   Items[FILEITEMS];
    uint32  Gold;
    } HEROFILE;

static void HeroToFile ( HEROFILE * File, const HERO * Hero ) {

    memset ( File, 0, sizeof ( *File ) );
    File->Body = Hero->Body;
    File->Experience = Hero->Experience;
    File->HitPoints = Hero->HitPoints;
    File->Weapon = Hero->Weapon;
    File->Armor = Hero->Armor;
    File->Shield = Hero->Shield;
    memcpy ( File->Items, Hero->Items, FILEITEMS );
    File->Gold = Hero->Gold;
}

// Reads the hero, and the rest of the bag when the save has one
static int ReadHero ( FILE * Source, HERO * Hero ) {

    HEROFILE    File;
    uint32      Mark = 0;
    long        Here;

    if ( fread ( &File, sizeof ( File ), 1, Source ) != 1 ) { return 0; }

    memset ( Hero, 0, sizeof ( *Hero ) );
    Hero->Body = File.Body;
    Hero->Experience = File.Experience;
    Hero->HitPoints = File.HitPoints;
    Hero->Weapon = File.Weapon;
    Hero->Armor = File.Armor;
    Hero->Shield = File.Shield;
    memcpy ( Hero->Items, File.Items, FILEITEMS );
    Hero->Gold = File.Gold;

    Here = ftell ( Source );

    if ( fread ( &Mark, 4, 1, Source ) == 1 && Mark == BAGMARK ) {

        fread ( Hero->Items + FILEITEMS, 1, MAXITEMS - FILEITEMS, Source );

    } else {

        fseek ( Source, Here, SEEK_SET );
    }

    return 1;
}
