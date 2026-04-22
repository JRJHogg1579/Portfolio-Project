#pragma once
#include <string>
#include <GL\glew.h>

enum TEXTURE_TAG
{
	SCENEFBO_TEXTURE,
	UIFBO_TEXTURE,
	WATERFBO_TEXTURE,
	TREE_TEXTURE,
	FONT_TEXTURE,
	BACKGROUND_TEXTURE,
	LOADING_TEXTURE,
	METALTILE_TEXTURE,
	WATER_TEXTURE,
	WOOD_TEXTURE,
	CLOTH_TEXTURE,
	ARROW_TEXTURE,
	ROCK_TEXTURE,
	SAND_TEXTURE,
	GRASS_TEXTURE,
	STRING_TEXTURE,
	NULL_TEXTURE_TAG
};

class Texture
{


public:
	Texture(TEXTURE_TAG tag) : textureTag(tag) {};
	
	void load(const std::string& fileName);
	void loadNormals(const std::string& fileName);
	void Bind(unsigned int unit); // bind upto 32 textures
	void SetID(GLuint textureid) { textureHandler = textureid; }
	GLuint getID() { return textureHandler; }
	~Texture();
	TEXTURE_TAG GetTag() { return textureTag; }

protected:

private:
	TEXTURE_TAG textureTag = NULL_TEXTURE_TAG;
	GLuint textureHandler;
};