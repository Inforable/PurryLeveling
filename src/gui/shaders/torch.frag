uniform sampler2D texture;
uniform vec2    lightPos;  // in pixels
uniform float   radius;
uniform float   falloff;

void main()
{
    vec2 uv     = gl_FragCoord.xy;
    float dist  = distance(uv, lightPos);
    float factor= clamp((dist - radius)/falloff, 0.0, 1.0);
    vec4 col    = texture2D(texture, gl_TexCoord[0].xy);
    col.rgb    *= 1.0 - factor;   // darken outside radius
    gl_FragColor= col;
}