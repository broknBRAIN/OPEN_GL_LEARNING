#version 330 core 
in vec3 outColor;
in vec2 TexCoord;

out vec4 fragColor;

uniform sampler2D ourTexture;
uniform sampler2D ourTexture1;

void main()
{
    fragColor = mix(texture(ourTexture, TexCoord), texture(ourTexture1, TexCoord), 0.3f);
}
