/* The HD-2D renderer (prototype, towns only).

   The flat art already shows buildings from the front: rows of wall tiles with
   rows of roof tiles above. So each wall column is stood up at its bottom row
   and the roof laid on top of it. Everything raised stays inside the ground
   the original building covered, so collisions need no change. */
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#define HD2D_NEEDS_D3D
#include <windows.h>
#include <d3dcompiler.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "hd2d.h"

#define SCREEN_H 200
static float g_pitch = 0.65f;   /* camera, radians below the horizon */
#define TALL 1.25f              /* height of one wall tile, in ground tiles */
#define FOV 0.488f              /* vertical, radians */
#define GRASS 21

/* ---- what each tile of the town set is ---- */

enum { FLAT, ROOF, WALL, TREE, PROP, BLOCK, LOW };

static unsigned char tile_class(int t) {
    switch (t) {
    case 199: case 215: case 216: case 228:
        return ROOF;
    case 2: case 182: case 183: case 185: case 186: case 187: case 197: case 198: case 200:
    case 203: case 204: case 213: case 214: case 219: case 220:
        return WALL;
    case 178: case 179: case 180: case 194: case 195: case 196: case 208: case 209:
    case 210: case 211: case 212:
        return TREE;
    case 6: case 42: case 43: case 58: case 59: case 181: case 188:
        return PROP;
    case 184: case 226: case 240:
        return BLOCK;
    case 201: case 202: case 217: case 218:
        return LOW;
    }
    return FLAT;
}

/* ---- shaders ---- */

static const char SHADERS[] =
    "Texture2D atlas : register(t0);\n"
    "Texture2D second : register(t1);\n"
    "SamplerState smooth : register(s0);\n"
    "cbuffer Camera : register(b0) {\n"
    "    float4 eye; float4 up; float4 forward; float4 lens;\n"  /* lens: tan x, tan y, focus, time */
    "    float4 sizes;\n"                                       /* frame w, h, target w, h */
    "    float4 look;\n"                                        /* blur, bloom, vignette, clouds */
    "    float4 weather;\n"                                     /* rain, flash, sun shower */
    "};\n"
    "struct In { float3 position : POSITION; float2 local : TEXCOORD0; float2 origin : TEXCOORD1;\n"
    "            float4 color : COLOR; float kind : TEXCOORD2; };\n"
    "struct Out { float4 position : SV_Position; float2 local : TEXCOORD0; float2 origin : TEXCOORD1;\n"
    "             float4 color : COLOR; float kind : TEXCOORD2; float depth : TEXCOORD3;\n"
    "             float2 ground : TEXCOORD4; float height : TEXCOORD5; };\n"
    "Out world_vertex(In v) {\n"
    "    Out o;\n"
    "    float3 d = v.position - eye.xyz;\n"
    "    float x = d.x, y = dot(d, up.xyz), z = dot(d, forward.xyz);\n"
    "    o.position = float4(x / lens.x, y / lens.y, (z - 1) * 200 / 199, z);\n"
    "    o.local = v.local; o.origin = v.origin; o.color = v.color; o.kind = v.kind;\n"
    "    o.depth = z; o.ground = v.position.xz; o.height = v.position.y;\n"
    "    return o;\n"
    "}\n"
    /* Pixel art without shimmer: only the screen pixel on a border blends. */
    "float4 art(float2 origin, float2 local) {\n"
    "    float2 w = max(fwidth(local), 1e-4);\n"
    "    float2 t = floor(local) + 0.5 + clamp((frac(local) - 0.5) / w, -0.5, 0.5);\n"
    "    t = clamp(t, 0.5, 15.5);\n"
    "    return atlas.SampleLevel(smooth, (origin + t) / 256, 0);\n"
    "}\n"
    "float hash(float2 p) { return frac(sin(dot(p, float2(127.1, 311.7))) * 43758.5453); }\n"
    "float value(float2 p) {\n"
    "    float2 i = floor(p), f = frac(p);\n"
    "    f = f * f * (3 - 2 * f);\n"
    "    return lerp(lerp(hash(i), hash(i + float2(1, 0)), f.x),\n"
    "                lerp(hash(i + float2(0, 1)), hash(i + float2(1, 1)), f.x), f.y);\n"
    "}\n"
    /* Cloud shadows drifting over the ground, in tiles. */
    "float clouds(float2 ground, float time) {\n"
    "    float2 p = (ground + float2(time * 1.1, time * 0.45)) / 7;\n"
    "    float n = 0.65 * value(p) + 0.35 * value(p * 2.3);\n"
    "    return smoothstep(0.45, 0.68, n);\n"
    "}\n"
    "float4 world_pixel(Out p) : SV_Target {\n"
    "    int kind = (int)(p.kind + 0.5);\n"
    "    float focus = saturate(0.5 + (p.depth - lens.z) / (lens.z * 0.8));\n"
    "    if (kind == 2) {\n"                                    /* soft shadow */
    "        float a = p.color.a * saturate(1 - dot(p.local, p.local));\n"
    "        return float4(0, 0, 0, a);\n"
    "    }\n"
    "    if (kind == 3) {\n"                                    /* light */
    "        float a = saturate(1 - length(p.local));\n"
    "        return float4(p.color.rgb * a * a * p.color.a, 0);\n"
    "    }\n"
    "    if (kind == 5) {\n"                                    /* a falling drop */
    "        float a = p.color.a * (1 - abs(p.local.x)) * saturate(1 - p.local.y * p.local.y);\n"
    "        return float4(p.color.rgb * a, a * 0.5);\n"
    "    }\n"
    "    if (kind == 6) {\n"                                    /* the ring where it lands */
    "        float r = length(p.local);\n"
    "        float a = p.color.a * saturate(1 - abs(r - 0.75) * 5);\n"
    "        return float4(p.color.rgb * a, a * 0.4);\n"
    "    }\n"
    "    if (kind == 4) {\n"                                    /* shadow fading away from a wall */
    "        return float4(0, 0, 0, p.color.a * saturate(1 - p.local.x));\n"
    "    }\n"
    "    float4 c = art(p.origin, p.local);\n"
    "    if (c.a < 0.5) discard;\n"
    "    c.rgb /= c.a;\n"
    /* sun light, then a cool haze far to the north */
    "    c.rgb *= p.color.rgb;\n"
    "    float cloud = clouds(p.ground, lens.w);\n"
    "    c.rgb *= 1 - look.w * 1.1 * cloud * float3(1.0, 0.92, 0.75);\n"
    /* wet ground, with puddles that mirror the sky and ripple */
    "    float rain = weather.x;\n"
    "    float wet = max(rain, weather.z * 0.6);\n"
    "    if (wet > 0 && (int)(p.kind + 0.5) == 0) {\n"
    "        c.rgb *= 1 - 0.18 * rain;\n"
    "        if (p.height < 0.05) {\n"
    "            float n = 0.7 * value(p.ground / 2.1) + 0.3 * value(p.ground * 1.9);\n"
    "            float puddle = smoothstep(0.60, 0.68, n) * saturate(wet * 1.6);\n"
    "            float2 cell = floor(p.ground * 1.5);\n"
    "            float phase = frac(lens.w * 1.4 + hash(cell));\n"
    "            float2 centre = float2(hash(cell + 3.1), hash(cell + 7.7)) * 0.4 + 0.3;\n"
    "            float d = length(frac(p.ground * 1.5) - centre);\n"
    "            float ring = saturate(1 - abs(d - phase * 0.34) * 22) * (1 - phase);\n"
    "            float3 mirror = c.rgb * 0.45 + float3(0.22, 0.30, 0.42);\n"
    "            c.rgb = lerp(c.rgb, mirror, puddle) + ring * puddle * 0.5;\n"
    "        }\n"
    "    }\n"
    "    float haze = saturate((p.depth - lens.z * 1.05) / (lens.z * 0.7));\n"
    "    c.rgb = lerp(c.rgb, float3(0.62, 0.72, 0.84), haze * 0.55);\n"
    "    return float4(c.rgb, focus);\n"
    "}\n"
    "struct Screen { float4 position : SV_Position; float2 uv : TEXCOORD0; };\n"
    "Screen screen_vertex(uint id : SV_VertexID) {\n"
    "    Screen s;\n"
    "    s.uv = float2((id << 1) & 2, id & 2);\n"
    "    s.position = float4(s.uv * float2(2, -2) + float2(-1, 1), 0, 1);\n"
    "    return s;\n"
    "}\n"
    "float3 soft(float2 uv, float level) {\n"
    "    float2 d = exp2(level) / sizes.zw * 0.6;\n"
    "    return (atlas.SampleLevel(smooth, uv + d, level).rgb + atlas.SampleLevel(smooth, uv - d, level).rgb\n"
    "          + atlas.SampleLevel(smooth, uv + float2(d.x, -d.y), level).rgb\n"
    "          + atlas.SampleLevel(smooth, uv + float2(-d.x, d.y), level).rgb) / 4;\n"
    "}\n"
    /* Depth of field, bloom, warm grading and darkened corners. */
    "float4 finish_pixel(Screen s) : SV_Target {\n"
    "    float4 here = atlas.SampleLevel(smooth, s.uv, 0);\n"
    "    float blur = saturate((abs(here.a - 0.5) - 0.11) * 2.6);\n"
    "    blur = max(blur, smoothstep(0.34, 0.52, abs(s.uv.y - 0.52)) * 0.7);\n"
    "    float level = blur * look.x * 3.0 * saturate(sizes.w / 720);\n"
    "    float3 color = level > 0.05 ? soft(s.uv, level) : here.rgb;\n"
    "    float3 light = 0;\n"
    "    for (int i = 3; i <= 5; i++) {\n"
    "        float3 c = soft(s.uv, i);\n"
    "        light += max(c - 0.68, 0);\n"
    "    }\n"
    "    color += light * float3(0.55, 0.48, 0.38) * look.y * 2.2;\n"
    "    color *= 1 + weather.z * float3(0.08, 0.05, 0.0);\n"
    "    color = lerp(color, color * color * (3 - 2 * color), 0.18);\n"
    "    color *= float3(1.05, 1.0, 0.92);\n"
    "    float2 c = s.uv * 2 - 1;\n"
    /* a storm: dull, bluish light and two sheets of rain */
    "    float rain = weather.x;\n"
    "    if (rain > 0) {\n"
    "        float grey = dot(color, float3(0.3, 0.6, 0.1));\n"
    "        color = lerp(color, grey * float3(0.78, 0.86, 1.05), 0.45 * rain) * (1 - 0.28 * rain);\n"
    "    }\n"
    "    color = color * (1 + 1.1 * weather.y) + weather.y * float3(0.10, 0.13, 0.22);\n"
    "    color *= 1 - look.z * dot(c * c, c * c);\n"
    "    return float4(color, 1);\n"
    "}\n"
    /* The game's menus and dialogs, flat and crisp, on top. */
    "float4 ui_pixel(Screen s) : SV_Target {\n"
    "    float2 size; second.GetDimensions(size.x, size.y);\n"      /* finer with OpenDyslexic */
    "    float2 texel = s.uv * size;\n"
    "    float2 scale = max(sizes.zw / size, 1);\n"
    "    float2 d = frac(texel) - 0.5, flat_part = 0.5 - 0.5 / scale;\n"
    "    float2 f = (d - clamp(d, -flat_part, flat_part)) * scale + 0.5;\n"
    "    return second.SampleLevel(smooth, (floor(texel) + f) / size, 0);\n"
    "}\n";

/* ---- Direct3D objects ---- */

typedef struct { float position[3], local[2], origin[2], color[4], kind; } Vertex;
#define MAX_VERTICES 320000

static ID3D11VertexShader *g_world_vs, *g_screen_vs;
static ID3D11PixelShader *g_world_ps, *g_finish_ps, *g_ui_ps;
static ID3D11InputLayout *g_layout;
static ID3D11Buffer *g_vertices, *g_constants;
static ID3D11SamplerState *g_sampler;
static ID3D11BlendState *g_blend;
static ID3D11DepthStencilState *g_depth_write, *g_depth_read;
static ID3D11RasterizerState *g_raster;
static ID3D11Texture2D *g_atlas, *g_sprite_atlas, *g_ui, *g_scene, *g_depth;
static ID3D11ShaderResourceView *g_atlas_view, *g_sprite_view, *g_ui_view, *g_scene_view;
static ID3D11RenderTargetView *g_scene_target;
static ID3D11DepthStencilView *g_depth_view;
static int g_scene_width, g_scene_height, g_ui_width, g_ready;
static int g_ui_lines = 1;

#define DROP(object) if (object) { IUnknown_Release((IUnknown *)(object)); object = NULL; }

void HD2D_Release(void) {
    DROP(g_world_vs) DROP(g_screen_vs) DROP(g_world_ps) DROP(g_finish_ps) DROP(g_ui_ps)
    DROP(g_layout) DROP(g_vertices) DROP(g_constants) DROP(g_sampler) DROP(g_blend)
    DROP(g_depth_write) DROP(g_depth_read) DROP(g_raster)
    DROP(g_atlas_view) DROP(g_sprite_view) DROP(g_ui_view) DROP(g_scene_view)
    DROP(g_scene_target) DROP(g_depth_view)
    DROP(g_atlas) DROP(g_sprite_atlas) DROP(g_ui) DROP(g_scene) DROP(g_depth)
    g_scene_width = g_scene_height = g_ui_width = g_ready = 0;
}

static ID3DBlob *compile(const char *entry, const char *target) {
    ID3DBlob *code = NULL, *errors = NULL;
    if (FAILED(D3DCompile(SHADERS, sizeof SHADERS - 1, NULL, NULL, NULL, entry, target, 0, 0,
                          &code, &errors)))
        code = NULL;
    if (errors) {
        if (!code) OutputDebugStringA(ID3D10Blob_GetBufferPointer(errors));
        ID3D10Blob_Release(errors);
    }
    return code;
}

static ID3D11Texture2D *texture(ID3D11Device *device, int width, int height,
                                ID3D11ShaderResourceView **view) {
    D3D11_TEXTURE2D_DESC desc = { 0 };
    ID3D11Texture2D *result = NULL;
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    if (FAILED(ID3D11Device_CreateTexture2D(device, &desc, NULL, &result))) return NULL;
    if (FAILED(ID3D11Device_CreateShaderResourceView(device, (ID3D11Resource *)result, NULL, view))) {
        ID3D11Texture2D_Release(result);
        return NULL;
    }
    return result;
}

static int create(ID3D11Device *device) {
    static const D3D11_INPUT_ELEMENT_DESC elements[] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 1, DXGI_FORMAT_R32G32_FLOAT, 0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 28, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 2, DXGI_FORMAT_R32_FLOAT, 0, 44, D3D11_INPUT_PER_VERTEX_DATA, 0 },
    };
    D3D11_BUFFER_DESC vertices = { sizeof(Vertex) * MAX_VERTICES, D3D11_USAGE_DYNAMIC,
                                   D3D11_BIND_VERTEX_BUFFER, D3D11_CPU_ACCESS_WRITE };
    D3D11_BUFFER_DESC constants = { 112, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER };
    D3D11_SAMPLER_DESC sampler = { 0 };
    D3D11_BLEND_DESC blend = { 0 };
    D3D11_DEPTH_STENCIL_DESC depth = { 0 };
    D3D11_RASTERIZER_DESC raster = { 0 };
    ID3DBlob *code[5];
    int i, ok = 1;

    code[0] = compile("world_vertex", "vs_4_0");
    code[1] = compile("screen_vertex", "vs_4_0");
    code[2] = compile("world_pixel", "ps_4_0");
    code[3] = compile("finish_pixel", "ps_4_0");
    code[4] = compile("ui_pixel", "ps_4_0");
    for (i = 0; i < 5; i++) ok &= code[i] != NULL;
    if (ok) {
        const void *data[5];
        SIZE_T size[5];
        for (i = 0; i < 5; i++) {
            data[i] = ID3D10Blob_GetBufferPointer(code[i]);
            size[i] = ID3D10Blob_GetBufferSize(code[i]);
        }
        ok = SUCCEEDED(ID3D11Device_CreateVertexShader(device, data[0], size[0], NULL, &g_world_vs))
            && SUCCEEDED(ID3D11Device_CreateVertexShader(device, data[1], size[1], NULL, &g_screen_vs))
            && SUCCEEDED(ID3D11Device_CreatePixelShader(device, data[2], size[2], NULL, &g_world_ps))
            && SUCCEEDED(ID3D11Device_CreatePixelShader(device, data[3], size[3], NULL, &g_finish_ps))
            && SUCCEEDED(ID3D11Device_CreatePixelShader(device, data[4], size[4], NULL, &g_ui_ps))
            && SUCCEEDED(ID3D11Device_CreateInputLayout(device, elements, 5, data[0], size[0], &g_layout));
    }
    for (i = 0; i < 5; i++) if (code[i]) ID3D10Blob_Release(code[i]);

    sampler.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampler.AddressU = sampler.AddressV = sampler.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.MaxLOD = D3D11_FLOAT32_MAX;
    /* Premultiplied alpha; the scene's alpha holds the focus and is kept. */
    blend.RenderTarget[0].BlendEnable = TRUE;
    blend.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
    blend.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    blend.RenderTarget[0].BlendOp = blend.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blend.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ZERO;
    blend.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;
    blend.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    depth.DepthEnable = TRUE;
    depth.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    depth.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    raster.FillMode = D3D11_FILL_SOLID;
    raster.CullMode = D3D11_CULL_NONE;
    raster.DepthClipEnable = TRUE;
    ok = ok
        && SUCCEEDED(ID3D11Device_CreateBuffer(device, &vertices, NULL, &g_vertices))
        && SUCCEEDED(ID3D11Device_CreateBuffer(device, &constants, NULL, &g_constants))
        && SUCCEEDED(ID3D11Device_CreateSamplerState(device, &sampler, &g_sampler))
        && SUCCEEDED(ID3D11Device_CreateBlendState(device, &blend, &g_blend))
        && SUCCEEDED(ID3D11Device_CreateRasterizerState(device, &raster, &g_raster))
        && SUCCEEDED(ID3D11Device_CreateDepthStencilState(device, &depth, &g_depth_write));
    depth.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    ok = ok && SUCCEEDED(ID3D11Device_CreateDepthStencilState(device, &depth, &g_depth_read))
        && (g_atlas = texture(device, 256, 256, &g_atlas_view)) != NULL
        && (g_sprite_atlas = texture(device, 256, 256, &g_sprite_view)) != NULL;
    return ok;
}

/* The scene is drawn at the size it is shown, with mipmaps to blur it. */
static int resize(ID3D11Device *device, int width, int height, int frame_width) {
    if (width != g_scene_width || height != g_scene_height) {
        D3D11_TEXTURE2D_DESC desc = { 0 };
        DROP(g_scene_view) DROP(g_scene_target) DROP(g_scene) DROP(g_depth_view) DROP(g_depth)
        g_scene_width = 0;
        desc.Width = width;
        desc.Height = height;
        desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        desc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        if (FAILED(ID3D11Device_CreateTexture2D(device, &desc, NULL, &g_scene))
            || FAILED(ID3D11Device_CreateShaderResourceView(device, (ID3D11Resource *)g_scene, NULL, &g_scene_view))
            || FAILED(ID3D11Device_CreateRenderTargetView(device, (ID3D11Resource *)g_scene, NULL, &g_scene_target)))
            return 0;
        desc.MipLevels = 1;
        desc.MiscFlags = 0;
        desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
        desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        if (FAILED(ID3D11Device_CreateTexture2D(device, &desc, NULL, &g_depth))
            || FAILED(ID3D11Device_CreateDepthStencilView(device, (ID3D11Resource *)g_depth, NULL, &g_depth_view)))
            return 0;
        g_scene_width = width;
        g_scene_height = height;
    }
    if (frame_width * g_ui_lines != g_ui_width) {  /* both sides of the interface scale */
        DROP(g_ui_view) DROP(g_ui)
        if ((g_ui = texture(device, frame_width * g_ui_lines, SCREEN_H * g_ui_lines, &g_ui_view)) == NULL) return 0;
        g_ui_width = frame_width * g_ui_lines;
    }
    return 1;
}

/* ---- textures from the game's art ---- */

/* Tile set in colour. Tiles that stand up get their grass background cut out. */
static void upload_tiles(ID3D11DeviceContext *context, const Scene *scene, const unsigned *palette) {
    static unsigned pixels[256 * 256];
    unsigned char grass[256] = { 0 };
    int t, x, y;
    for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++) grass[scene->tileset[(GRASS / 16 * 16 + y) * 256 + GRASS % 16 * 16 + x]] = 1;
    for (t = 0; t < 256; t++) {
        int ox = t % 16 * 16, oy = t / 16 * 16, kind = tile_class(t);
        for (y = 0; y < 16; y++) {
            for (x = 0; x < 16; x++) {
                int index = scene->tileset[(oy + y) * 256 + ox + x];
                int cut = (kind == PROP || kind == TREE) && grass[index];
                pixels[(oy + y) * 256 + ox + x] = cut ? 0 : 0xFF000000u | palette[index];
            }
        }
    }
    ID3D11DeviceContext_UpdateSubresource(context, (ID3D11Resource *)g_atlas, 0, NULL, pixels, 1024, 0);
}

static void upload_sprites(ID3D11DeviceContext *context, const Scene *scene, const unsigned *palette) {
    static unsigned pixels[256 * 256];
    int i, x, y;
    for (i = 0; i < scene->sprite_count; i++) {
        for (y = 0; y < 16; y++) {
            for (x = 0; x < 16; x++) {
                int index = scene->sprites[i].pixels[y * 16 + x];
                pixels[(i / 16 * 16 + y) * 256 + i % 16 * 16 + x] =
                    index == scene->transparent ? 0 : 0xFF000000u | palette[index];
            }
        }
    }
    ID3D11DeviceContext_UpdateSubresource(context, (ID3D11Resource *)g_sprite_atlas, 0, NULL, pixels, 1024, 0);
}

/* ---- building the geometry ---- */

static Vertex *g_out;
static int g_used;
/* Shadows and light are blended, so they are drawn after everything solid. */
static Vertex g_effects[MAX_VERTICES / 4];
static int g_effect_count;

/* Corners go top left, top right, bottom right, bottom left. */
static void quad(const float p[4][3], int tile, float shade, float alpha, int kind,
                 const float local[4][2], float r, float g, float b) {
    static const int order[6] = { 0, 1, 2, 0, 2, 3 };
    int i;
    int effect = kind >= 2;      /* blended: shadows, light, rain */
    if (effect ? g_effect_count + 6 > MAX_VERTICES / 4 : g_used + 6 > MAX_VERTICES) return;
    for (i = 0; i < 6; i++) {
        Vertex *v = effect ? &g_effects[g_effect_count++] : &g_out[g_used++];
        int c = order[i];
        memcpy(v->position, p[c], sizeof v->position);
        memcpy(v->local, local[c], sizeof v->local);
        v->origin[0] = (float)(tile % 16 * 16);
        v->origin[1] = (float)(tile / 16 * 16);
        v->color[0] = r * shade;
        v->color[1] = g * shade;
        v->color[2] = b * shade;
        v->color[3] = alpha;
        v->kind = (float)kind;
    }
}

static const float TILE_UV[4][2] = { { 0, 0 }, { 16, 0 }, { 16, 16 }, { 0, 16 } };
static const float DISC_UV[4][2] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };

/* The lower half of the hedge tile is grass, not hedge. */
static const float HEDGE_UV[4][2] = { { 0, 0 }, { 16, 0 }, { 16, 9 }, { 0, 9 } };
#define FACE_UV(tile) ((tile) == 2 ? HEDGE_UV : TILE_UV)

static void top_face(float x, float z, float y, int tile, float shade) {
    float p[4][3] = { { x, y, z }, { x + 1, y, z }, { x + 1, y, z + 1 }, { x, y, z + 1 } };
    quad(p, tile, shade, 1, 0, TILE_UV, 0.97f, 0.95f, 0.91f);
}

static void south_face(float x, float z, float low, float high, int tile, float shade) {
    float p[4][3] = { { x, high, z }, { x + 1, high, z }, { x + 1, low, z }, { x, low, z } };
    quad(p, tile, shade, 1, 0, FACE_UV(tile), 1.0f, 0.97f, 0.93f);
}

static void side_face(float x, float z, float low, float high, int tile, int east) {
    float p[4][3] = { { x, high, east ? z + 1 : z }, { x, high, east ? z : z + 1 },
                      { x, low, east ? z : z + 1 }, { x, low, east ? z + 1 : z } };
    quad(p, tile, east ? 0.58f : 0.80f, 1, 0, FACE_UV(tile), 0.92f, 0.94f, 1.0f);
}

/* A flat disc on the ground: kind 2 darkens, kind 3 adds light. */
static void disc(float x, float y, float z, float rx, float rz, int kind, float alpha,
                 float r, float g, float b) {
    float p[4][3] = { { x - rx, y, z - rz }, { x + rx, y, z - rz }, { x + rx, y, z + rz }, { x - rx, y, z + rz } };
    quad(p, 0, 1, alpha, kind, DISC_UV, r, g, b);
}

/* A glow that faces the camera. */
static void spark(float x, float y, float z, float size, float alpha, float r, float g, float b) {
    float uy = cosf(g_pitch) * size, uz = -sinf(g_pitch) * size;
    float p[4][3] = { { x - size, y + uy, z + uz }, { x + size, y + uy, z + uz },
                      { x + size, y - uy, z - uz }, { x - size, y - uy, z - uz } };
    quad(p, 0, 1, alpha, 3, DISC_UV, r, g, b);
}

/* ---- the height field around the camera ---- */

#define COLS 64
#define ROWS 64
#define LIFT 8                  /* extra rows computed above and below */

typedef struct {
    short height;               /* in wall tiles; 0 is the ground */
    unsigned char top, low;     /* tile on top; LOW blocks are not whole tiles */
    unsigned char side[6];      /* wall art, bottom up */
} Cell;

static Cell g_cells[ROWS][COLS];
static unsigned char g_map[ROWS + LIFT * 2][COLS];
static int g_first_x, g_first_z;

static void build_cells(const Scene *scene) {
    int x, z, k;
    for (z = 0; z < ROWS + LIFT * 2; z++) {
        for (x = 0; x < COLS; x++) {
            int mx = g_first_x + x, mz = g_first_z + z - LIFT;
            /* Beyond the map the border tiles go on, as in the flat view. */
            mx = mx < 0 ? 0 : mx >= scene->map_width ? scene->map_width - 1 : mx;
            mz = mz < 0 ? 0 : mz >= scene->map_height ? scene->map_height - 1 : mz;
            g_map[z][x] = scene->tiles[mz * scene->map_width + mx];
        }
    }
    for (z = 0; z < ROWS; z++) {
        for (x = 0; x < COLS; x++) {
            int tile = g_map[z + LIFT][x], kind = tile_class(tile);
            Cell *c = &g_cells[z][x];
            memset(c, 0, sizeof *c);
            c->top = (unsigned char)(kind == FLAT ? tile : GRASS);
            if (kind == BLOCK) {
                c->height = 1;
                c->side[0] = (unsigned char)tile;
                c->top = (unsigned char)(tile == 184 ? 226 : tile);     /* the sign hangs in front */
            } else if (kind == LOW) {
                c->low = 1;
                c->top = (unsigned char)tile;
            }
        }
    }
    /* Stand the buildings up, column by column. */
    for (x = 0; x < COLS; x++) {
        for (z = ROWS + LIFT * 2 - 1; z >= 0; z--) {
            int walls = 0, roofs = 0, bottom = z, w, r;
            while (z >= 0 && tile_class(g_map[z][x]) == WALL) { walls++; z--; }
            if (!walls) continue;
            while (z >= 0 && tile_class(g_map[z][x]) == ROOF) { roofs++; z--; }
            z++;                                    /* the loop steps back once more */
            w = walls > 6 ? 6 : walls;
            /* A wall with no roof still needs one tile of depth. */
            for (r = 0; r < (roofs ? roofs : 1); r++) {
                int ground = bottom - r - LIFT;     /* from the front backwards */
                Cell *c;
                if (ground < 0 || ground >= ROWS) continue;
                c = &g_cells[ground][x];
                c->height = (short)w;
                c->top = roofs ? g_map[bottom - walls - r][x] : g_map[bottom - walls + 1][x];
                for (k = 0; k < w; k++) c->side[k] = g_map[bottom - k][x];
            }
        }
    }
}

static int height_at(int x, int z) {
    if (x < 0 || x >= COLS || z < 0 || z >= ROWS) return 0;
    return g_cells[z][x].height;
}

static void build_ground(float time) {
    int x, z, k;
    for (z = 0; z < ROWS; z++) {
        for (x = 0; x < COLS; x++) {
            const Cell *c = &g_cells[z][x];
            float wx = (float)(g_first_x + x), wz = (float)(g_first_z + z);
            float h = c->low ? 0.35f : c->height * TALL;
            top_face(wx, wz, h, c->top, c->height ? 1.06f : 1.0f);
            if (c->low) {
                south_face(wx, wz + 1, 0, h, c->top, 0.62f);
                continue;
            }
            for (k = 0; k < c->height; k++) {
                float low = k * TALL, high = low + TALL;
                if (height_at(x, z + 1) <= k) south_face(wx, wz + 1, low, high, c->side[k], 0.96f);
                if (height_at(x - 1, z) <= k) side_face(wx, wz, low, high, c->side[k], 0);
                if (height_at(x + 1, z) <= k) side_face(wx + 1, wz, low, high, c->side[k], 1);
            }
            /* Window and door light spilling on the street. */
            if (c->height && height_at(x, z + 1) == 0) {
                int t = c->side[0];
                if (t == 186 || t == 187 || t == 185 || t == 203 || t == 204 || t == 219 || t == 220)
                    disc(wx + 0.5f, 0.02f, wz + 1.5f, 1.2f, 1.0f, 3, 0.30f + 0.03f * sinf(time * 3 + wx),
                         1.0f, 0.72f, 0.38f);
            }
        }
    }
}

/* Shade at the foot of walls: the sun comes from the south west. */
static void build_shadows(void) {
    int x, z;
    for (z = 0; z < ROWS; z++) {
        for (x = 1; x < COLS; x++) {
            float wx = (float)(g_first_x + x), wz = (float)(g_first_z + z), length;
            int left = height_at(x - 1, z), here = height_at(x, z);
            if (left > here) {
                float p[4][3];
                static const float uv[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
                float y = here * TALL + 0.015f;
                length = 0.55f * (left - here) + 0.25f;
                p[0][0] = p[3][0] = wx;
                p[1][0] = p[2][0] = wx + length;
                p[0][2] = p[1][2] = wz;
                p[2][2] = p[3][2] = wz + 1;
                p[0][1] = p[1][1] = p[2][1] = p[3][1] = y;
                quad((const float (*)[3])p, 0, 1, 0.42f, 4, uv, 0, 0, 0);
            }
            if (!here && height_at(x, z - 1) > 0)
                disc(wx + 0.5f, 0.012f, wz, 0.9f, 0.45f, 2, 0.45f, 0, 0, 0);
        }
    }
}

/* Trees, flowers and rocks stand as cut-outs. */
static void build_props(float time) {
    int x, z;
    for (z = 0; z < ROWS; z++) {
        for (x = 0; x < COLS; x++) {
            int tile = g_map[z + LIFT][x], kind = tile_class(tile), level = 0, base = z;
            float wx = (float)(g_first_x + x), wz;
            if (kind != PROP && kind != TREE) continue;
            if (kind == TREE)
                while (base + 1 < ROWS && tile_class(g_map[base + 1 + LIFT][x]) == TREE && level < 2) { base++; level++; }
            wz = (float)(g_first_z + base) + 0.75f;
            {
                float low = level * TALL, high = low + TALL;
                float p[4][3] = { { wx, high, wz }, { wx + 1, high, wz }, { wx + 1, low, wz }, { wx, low, wz } };
                quad(p, tile, 1.0f, 1, 0, TILE_UV, 1.04f, 1.0f, 0.94f);
            }
            if (!level) disc(wx + 0.62f, 0.02f, wz, 0.6f, 0.35f, 2, 0.45f, 0, 0, 0);
            if (tile == 181) {                      /* the orange lamps */
                float flicker = 0.9f + 0.1f * sinf(time * 7 + wx * 3 + wz);
                disc(wx + 0.5f, 0.03f, wz, 2.2f, 1.8f, 3, 0.42f * flicker, 1.0f, 0.62f, 0.22f);
                spark(wx + 0.5f, TALL * 0.55f, wz + 0.05f, 0.65f, 0.45f * flicker, 1.0f, 0.66f, 0.28f);
            }
        }
    }
}

static float noise(int n, int channel) {
    unsigned v = (unsigned)n * 2654435761u + (unsigned)channel * 40503u;
    v ^= v >> 13;
    v *= 1274126177u;
    return (v >> 8 & 0xFFFF) / 65535.0f;
}

/* Motes drifting in the light, and the fountain's spray. */
static void build_particles(float cx, float cz, float time) {
    int i, x, z;
    for (i = 0; i < 70; i++) {
        float life = time * (0.04f + 0.05f * noise(i, 3)) + noise(i, 4);
        float phase = life - floorf(life);
        float px = floorf(cx / 28) * 28 + noise(i, 1) * 28 + sinf(time * 0.5f + i) * 0.6f;
        float pz = floorf(cz / 18) * 18 + noise(i, 2) * 18;
        while (px < cx - 14) px += 28;
        while (px > cx + 14) px -= 28;
        while (pz < cz - 10) pz += 18;
        while (pz > cz + 8) pz -= 18;
        spark(px, 0.2f + phase * 3.2f, pz, 0.06f + 0.05f * noise(i, 5),
              0.8f * sinf(phase * 3.14159f), 1.0f, 0.9f, 0.55f);
    }
    for (z = 0; z < ROWS; z++) {
        for (x = 0; x < COLS; x++) {
            if (g_map[z + LIFT][x] != 201) continue;        /* top left of the fountain */
            for (i = 0; i < 24; i++) {
                float t = time * 0.9f + noise(i, 7);
                float phase = t - floorf(t), angle = noise(i, 8) * 6.283f;
                float reach = phase * (0.35f + 0.4f * noise(i, 9));
                spark(g_first_x + x + 1 + cosf(angle) * reach,
                      0.5f + 3.2f * phase * (1 - phase),
                      g_first_z + z + 1 + sinf(angle) * reach * 0.7f,
                      0.09f, 0.9f * (1 - phase), 0.65f, 0.82f, 1.0f);
            }
        }
    }
}

static void build_footprints(const Scene *scene) {
    int i;
    for (i = 0; i < scene->sprite_count; i++)
        disc(scene->sprites[i].x / 16.0f + 0.5f, 0.025f, scene->sprites[i].y / 16.0f + 0.8f,
             0.55f, 0.32f, 2, 0.55f, 0, 0, 0);
}

static void build_characters(const Scene *scene) {
    int i;
    for (i = 0; i < scene->sprite_count; i++) {
        float x = scene->sprites[i].x / 16.0f, z = scene->sprites[i].y / 16.0f + 0.8f;
        float p[4][3] = { { x, TALL, z }, { x + 1, TALL, z }, { x + 1, 0, z }, { x, 0, z } };
        quad(p, i, 1.08f, 1, 0, TILE_UV, 1.0f, 0.99f, 0.97f);
    }
}

/* ---- rain ---- */

#define RAIN_WIDE 40.0f         /* tiles around the camera that get drops */
#define RAIN_DEEP 34.0f
#define RAIN_FROM 9.0f          /* height the drops start at */

/* Each drop has its own spot on the world: it falls to it, hitting the ground
   or whatever roof or wall top is there, and splashes. */
static void build_rain(float cx, float cz, float rain, int sunny, float time) {
    static const float STREAK_UV[4][2] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
    int i, count = (int)(2200 * rain);
    float left = cx - RAIN_WIDE / 2, back = cz - RAIN_DEEP * 0.68f;
    for (i = 0; i < count; i++) {
        float period = 0.55f + 0.35f * noise(i, 11);
        float turn = time / period + noise(i, 12);
        int cycle = (int)turn;
        float phase = turn - cycle, x, z, ground = 0;
        int n = i + cycle * 7919, col, row;
        x = noise(n, 13) * RAIN_WIDE;
        z = noise(n, 14) * RAIN_DEEP;
        x += RAIN_WIDE * ceilf((left - x) / RAIN_WIDE);
        z += RAIN_DEEP * ceilf((back - z) / RAIN_DEEP);
        col = (int)floorf(x) - g_first_x;
        row = (int)floorf(z) - g_first_z;
        if (col >= 0 && col < COLS && row >= 0 && row < ROWS)
            ground = g_cells[row][col].low ? 0.35f : g_cells[row][col].height * TALL;
        if (phase < 0.78f) {
            float up = (1 - phase / 0.78f) * RAIN_FROM, length = 0.55f + 0.3f * noise(i, 15);
            float low = ground + up, high = low + length, w = 0.022f;
            float slant = 0.16f;                    /* the wind */
            float p[4][3] = { { x + slant * (up + length) - w, high, z }, { x + slant * (up + length) + w, high, z },
                              { x + slant * up + w, low, z }, { x + slant * up - w, low, z } };
            quad(p, 0, 1, 0.75f, 5, STREAK_UV, sunny ? 1.0f : 0.74f, sunny ? 0.93f : 0.83f, sunny ? 0.72f : 1.0f);
        } else {
            float age = (phase - 0.78f) / 0.22f, r = 0.07f + 0.22f * age;
            disc(x, ground + 0.03f, z, r, r * 0.8f, 6, 0.8f * (1 - age), 0.80f, 0.88f, 1.0f);
            if (age < 0.5f) {                       /* droplets thrown up */
                float up = ground + 0.28f * age * (1 - age) * 4 * 0.5f + 0.04f;
                spark(x - r * 0.8f, up, z, 0.035f, 0.7f, 0.8f, 0.88f, 1.0f);
                spark(x + r * 0.8f, up, z, 0.035f, 0.7f, 0.8f, 0.88f, 1.0f);
            }
        }
    }
}

/* ---- a frame ---- */

int HD2D_Draw(ID3D11Device *device, ID3D11DeviceContext *context, ID3D11RenderTargetView *target,
              const RECT *area, const Scene *scene, const SceneLook *look, const unsigned *palette,
              const unsigned *ui) {
    g_ui_lines = look->ui_scale;
    int width = area->right - area->left, height = area->bottom - area->top;
    int solid, characters, blended;
    float camera[28], cx, cz, tan_y, tan_x, distance, time;
    const float sky[4] = { 0.55f, 0.66f, 0.80f, 1.0f }, black[4] = { 0, 0, 0, 1 };
    const float no_factor[4] = { 0 };
    D3D11_VIEWPORT viewport = { 0 };
    D3D11_MAPPED_SUBRESOURCE map;
    ID3D11ShaderResourceView *nothing[2] = { NULL, NULL };
    UINT stride = sizeof(Vertex), offset = 0;

    if (!g_ready) g_ready = create(device) ? 1 : -1;
    if (g_ready < 0 || !resize(device, width, height, scene->width)) return 0;

    time = (float)(GetTickCount() % 3600000) / 1000.0f;
    cx = (-scene->scroll_x + 160) / 16.0f;
    cz = (-scene->scroll_y + 100) / 16.0f + 0.4f;
    g_pitch = 0.50f + 0.45f * look->camera / 100.0f;
    tan_y = tanf(FOV / 2);
    tan_x = tan_y * width / height;
    distance = scene->width / 32.0f / tan_x;

    memset(camera, 0, sizeof camera);
    camera[0] = cx;                                 /* eye: south of and above the hero */
    camera[1] = distance * sinf(g_pitch) + 0.5f;
    camera[2] = cz + distance * cosf(g_pitch);
    camera[5] = cosf(g_pitch);                        /* up */
    camera[6] = -sinf(g_pitch);
    camera[9] = -sinf(g_pitch);                       /* forward */
    camera[10] = -cosf(g_pitch);
    camera[12] = tan_x;
    camera[13] = tan_y;
    camera[14] = distance;
    camera[15] = time;
    camera[16] = (float)scene->width;
    camera[17] = SCREEN_H;
    camera[18] = (float)width;
    camera[19] = (float)height;
    camera[20] = look->blur / 100.0f;
    camera[21] = look->bloom / 100.0f;
    camera[22] = look->vignette / 100.0f;
    camera[23] = look->clouds / 100.0f * (1 - 0.5f * look->rain);
    camera[24] = look->rain;
    camera[25] = look->flash;
    camera[26] = look->shower;

    upload_tiles(context, scene, palette);
    upload_sprites(context, scene, palette);
    ID3D11DeviceContext_UpdateSubresource(context, (ID3D11Resource *)g_ui, 0, NULL, ui, scene->width * look->ui_scale * 4, 0);
    ID3D11DeviceContext_UpdateSubresource(context, (ID3D11Resource *)g_constants, 0, NULL, camera, 0, 0);

    g_first_x = (int)floorf(cx) - COLS / 2;
    g_first_z = (int)floorf(cz) - ROWS * 3 / 4;
    build_cells(scene);

    if (FAILED(ID3D11DeviceContext_Map(context, (ID3D11Resource *)g_vertices, 0,
                                       D3D11_MAP_WRITE_DISCARD, 0, &map)))
        return 0;
    g_out = map.pData;
    g_used = g_effect_count = 0;
    build_ground(time);
    build_props(time);
    solid = g_used;
    build_characters(scene);
    characters = g_used;
    build_shadows();
    build_footprints(scene);
    if (look->rain <= 0) build_particles(cx, cz, time);    /* no motes in a storm */
    if (look->rain > 0) build_rain(cx, cz, look->rain, 0, time);
    else if (look->shower > 0) build_rain(cx, cz, look->shower * 0.45f, 1, time);
    if (g_effect_count > MAX_VERTICES - g_used) g_effect_count = MAX_VERTICES - g_used;
    memcpy(g_out + g_used, g_effects, g_effect_count * sizeof *g_effects);
    blended = g_used + g_effect_count;
    ID3D11DeviceContext_Unmap(context, (ID3D11Resource *)g_vertices, 0);

    /* 1: the world, with depth */
    ID3D11DeviceContext_PSSetShaderResources(context, 0, 2, nothing);
    ID3D11DeviceContext_OMSetRenderTargets(context, 1, &g_scene_target, g_depth_view);
    ID3D11DeviceContext_ClearRenderTargetView(context, g_scene_target, sky);
    ID3D11DeviceContext_ClearDepthStencilView(context, g_depth_view, D3D11_CLEAR_DEPTH, 1, 0);
    viewport.Width = (float)width;
    viewport.Height = (float)height;
    viewport.MaxDepth = 1;
    ID3D11DeviceContext_RSSetViewports(context, 1, &viewport);
    ID3D11DeviceContext_RSSetState(context, g_raster);
    ID3D11DeviceContext_IASetInputLayout(context, g_layout);
    ID3D11DeviceContext_IASetVertexBuffers(context, 0, 1, &g_vertices, &stride, &offset);
    ID3D11DeviceContext_IASetPrimitiveTopology(context, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D11DeviceContext_VSSetShader(context, g_world_vs, NULL, 0);
    ID3D11DeviceContext_PSSetShader(context, g_world_ps, NULL, 0);
    ID3D11DeviceContext_VSSetConstantBuffers(context, 0, 1, &g_constants);
    ID3D11DeviceContext_PSSetConstantBuffers(context, 0, 1, &g_constants);
    ID3D11DeviceContext_PSSetSamplers(context, 0, 1, &g_sampler);
    ID3D11DeviceContext_OMSetDepthStencilState(context, g_depth_write, 0);
    ID3D11DeviceContext_OMSetBlendState(context, NULL, no_factor, 0xFFFFFFFF);
    ID3D11DeviceContext_PSSetShaderResources(context, 0, 1, &g_atlas_view);
    ID3D11DeviceContext_Draw(context, solid, 0);
    ID3D11DeviceContext_PSSetShaderResources(context, 0, 1, &g_sprite_view);
    ID3D11DeviceContext_Draw(context, characters - solid, solid);
    /* shadows and light, over what is already there */
    ID3D11DeviceContext_OMSetDepthStencilState(context, g_depth_read, 0);
    ID3D11DeviceContext_OMSetBlendState(context, g_blend, no_factor, 0xFFFFFFFF);
    ID3D11DeviceContext_Draw(context, blended - characters, characters);

    /* 2: lens effects, into the window */
    ID3D11DeviceContext_PSSetShaderResources(context, 0, 2, nothing);
    ID3D11DeviceContext_OMSetRenderTargets(context, 1, &target, NULL);
    ID3D11DeviceContext_GenerateMips(context, g_scene_view);
    ID3D11DeviceContext_ClearRenderTargetView(context, target, black);
    viewport.TopLeftX = (float)area->left;
    viewport.TopLeftY = (float)area->top;
    ID3D11DeviceContext_RSSetViewports(context, 1, &viewport);
    ID3D11DeviceContext_IASetInputLayout(context, NULL);
    ID3D11DeviceContext_VSSetShader(context, g_screen_vs, NULL, 0);
    ID3D11DeviceContext_PSSetShader(context, g_finish_ps, NULL, 0);
    ID3D11DeviceContext_OMSetBlendState(context, NULL, no_factor, 0xFFFFFFFF);
    ID3D11DeviceContext_PSSetShaderResources(context, 0, 1, &g_scene_view);
    ID3D11DeviceContext_Draw(context, 3, 0);
    /* 3: the interface */
    ID3D11DeviceContext_PSSetShader(context, g_ui_ps, NULL, 0);
    ID3D11DeviceContext_PSSetShaderResources(context, 1, 1, &g_ui_view);
    ID3D11DeviceContext_OMSetBlendState(context, g_blend, no_factor, 0xFFFFFFFF);
    ID3D11DeviceContext_Draw(context, 3, 0);

    ID3D11DeviceContext_OMSetBlendState(context, NULL, no_factor, 0xFFFFFFFF);
    ID3D11DeviceContext_OMSetDepthStencilState(context, NULL, 0);
    ID3D11DeviceContext_RSSetState(context, NULL);
    ID3D11DeviceContext_PSSetShaderResources(context, 0, 2, nothing);
    return 1;
}
