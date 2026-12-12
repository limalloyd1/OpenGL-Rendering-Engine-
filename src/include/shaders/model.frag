#version 330 core

in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D texture_diffuse;
uniform bool hasTexture;
uniform vec4 color;

void main() {
	if (hasTexture) {
		FragColor = texture(texture_diffuse, TexCoord);
	} else 
		FragColor = color;
	
}
