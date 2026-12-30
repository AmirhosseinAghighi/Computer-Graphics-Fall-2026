#pragma once

#include "hq/Mesh.h"

// Every prop of the headquarters floor, one model per source file. A model stands on y = 0 at the
// origin and faces +z unless its comment says otherwise; place it with Mesh::at().
namespace team07::hq {

// Finishes shared by the models.
inline constexpr V kCharcoal{.17f, .185f, .19f}, kBlack{.075f, .08f, .088f}, kSteel{.60f, .62f, .63f};
inline constexpr V kIvory{.86f, .85f, .79f}, kGreen{.20f, .47f, .36f}, kRust{.72f, .33f, .17f};
inline const Paint kOak{V{.98f}, mat::oak, 2.0f}, kWalnut{V{1.f}, mat::walnut, 1.6f}, kBirch{V{1.f}, mat::birch, 1.5f};
inline const Paint kChrome = Paint(kSteel, mat::brushed, .4f).shine(), kBlackMetal = Paint(kCharcoal).shine();

// architecture/
void column(Mesh& m, bool steel, float height);
void ceilingStructure(Mesh& m, float ceiling);
void ventilation(Mesh& m);
void windowFrame(Mesh& m, float half, float sill, float lintel, float depth);
void pendant(Mesh& m, float drop, float radius, V shade, float power);
void wickerGlobe(Mesh& m, float drop, float radius, float power);
void trackLight(Mesh& m, float length, int heads);
void glassFrame(Mesh& m, float length, int bays, float top);
void glassDoor(Mesh& m, float width);
void balustrade(Mesh& m, float length);
void hamelinDoor(Mesh& m);
void switchPlate(Mesh& m, bool thermostat);

// furniture/
void taskChair(Mesh& m, V fabric, bool headrest);
void racingChair(Mesh& m);
void conferenceChair(Mesh& m, V fabric);
void counterStool(Mesh& m);
void benchDesk(Mesh& m, float width, float depth, bool dark);
void standingDesk(Mesh& m, float width, float depth, float height);
void sofa(Mesh& m, float width, float depth, int seats, V fabric, bool leftArm, bool rightArm);
void armchair(Mesh& m, V fabric);
void coffeeTable(Mesh& m, float width, float depth);
void conferenceTable(Mesh& m, V size);
void executiveDesk(Mesh& m, V size);
void sideboard(Mesh& m, V size);
void tieredSeating(Mesh& m);
void drawerPedestal(Mesh& m);
void pingPongTable(Mesh& m, V size);
void displayCase(Mesh& m, V size);

// tech/
struct ScreenStyle {
    float width = .56f, aspect = .60f;
    V shell = kBlack;
    bool arm = false, portrait = false, curved = false;
};
void monitor(Mesh& m, Show show, const ScreenStyle& style, float phase, int station);
void laptop(Mesh& m, Show show, bool stickers, float phase, int station, float open = 108);
void keyboard(Mesh& m, V body, bool backlit);
void mouse(Mesh& m, V body);
void headphones(Mesh& m, V cups);
void desktopTower(Mesh& m, bool glassSide);
void antonNode(Mesh& m);
void serverRack(Mesh& m, V size);
void deskPhone(Mesh& m);
void conferenceSpeaker(Mesh& m);
void debugBoard(Mesh& m);
void oscilloscope(Mesh& m);
void wallDisplay(Mesh& m, Show show, float width, float height);
void deploymentKiosk(Mesh& m);
void hooliBox(Mesh& m);
void deskFan(Mesh& m);
void usbDrive(Mesh& m);

// kitchen/
void kitchenCounter(Mesh& m, float length, float depth, float height);
void kitchenShelves(Mesh& m, float length);
void kitchenIsland(Mesh& m, V size);
void espressoMachine(Mesh& m);
void coffeeGrinder(Mesh& m);
void refrigerator(Mesh& m, V size);
void microwave(Mesh& m);
void faucetAndSink(Mesh& m);
void cerealDispensers(Mesh& m);
void recyclingBins(Mesh& m);
void paperTowels(Mesh& m);
void mug(Mesh& m, V glaze, bool coffee);
void bottle(Mesh& m, V glass, float height, float radius, const Region* label);
void snackBox(Mesh& m, int brand, V size);
void fruitBowl(Mesh& m);
void eatSign(Mesh& m);
void takeaway(Mesh& m);
void hamburger(Mesh& m);
void beverageCan(Mesh& m, V color);

// decor/
void wordmark(Mesh& m, float height, float depth, V left, V right, float glow, bool detailed = true);
void featureWall(Mesh& m, V size);
void acousticBaffles(Mesh& m, float width, float height);
void fiddleLeafFig(Mesh& m, float height, V pot);
void snakePlant(Mesh& m, float height, V pot);
void deskPlant(Mesh& m);
void framedPrint(Mesh& m, const Region& art, float width, float height, V frame);
void whiteboard(Mesh& m, const Region& art, float width, float height, bool legs);
void kanbanBoard(Mesh& m, float width, float height);
void bookRow(Mesh& m, float width, float height, int variant);
void deskLamp(Mesh& m, V color, Channel channel = Lamps);
void chessSet(Mesh& m);
void hoodie(Mesh& m, V fabric);
void backpack(Mesh& m, V fabric);
void paperStack(Mesh& m, const Region& art, int sheets);
void paperChaos(Mesh& m);
void stickyNotes(Mesh& m, int count, int seed);
void penCup(Mesh& m);
void goldChain(Mesh& m);
void trophy(Mesh& m);
void standingBike(Mesh& m, V frame);
void ledHalo(Mesh& m, float width, float height);
void gongFrame(Mesh& m);
void gongDisc(Mesh& m);
void rat(Mesh& m);
void breakGlassTequila(Mesh& m);
void pouf(Mesh& m, V fabric, float radius);
void alwaysBlueBall(Mesh& m, V color);

}  // namespace team07::hq
