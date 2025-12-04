#include"fbxmanager.h"

int main() {

	MyFBXManager manager;
	manager.Init();
	manager.Load("survival_character.fbx");
	manager.print();
	manager.SaveAllToTxt();
}