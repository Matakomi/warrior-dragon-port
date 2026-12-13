#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#define HD2D_NEEDS_D3D
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <stdio.h>
#include <string.h>
#include "video.h"

static const char SHADERS[] =
    "Texture2D image : register(t0);\n"
    "Texture2D spread_image : register(t1);\n"
    "SamplerState linear_clamp : register(s0);\n"
    "cbuffer Settings : register(b0) {\n"
    "    float2 source; float2 target;\n"
    "    float scanlines; float mask_type; float mask_strength; float mask_size;\n"
    "    float curvature; float vignette; float softness; float glow;\n"
    "    float grid; float2 cells; float unused;\n"
    "};\n"
    "struct Pixel { float4 position : SV_Position; float2 uv : TEXCOORD0; };\n"
    "Pixel vertex(uint id : SV_VertexID) {\n"
    "    Pixel p;\n"
    "    p.uv = float2((id << 1) & 2, id & 2);\n"
    "    p.position = float4(p.uv * float2(2, -2) + float2(-1, 1), 0, 1);\n"
    "    return p;\n"
    "}\n"
    /* Crisp pixels at any window size: a source pixel keeps its own colour
       everywhere except on the one screen pixel that straddles its border. */
    "float2 sharpen(float2 uv) {\n"
    "    float2 texel = uv * source;\n"
    "    float2 scale = max(lerp(target / source, 1, softness), 1);\n"
    "    float2 d = frac(texel) - 0.5;\n"
    "    float2 flat_part = 0.5 - 0.5 / scale;\n"
    "    float2 f = (d - clamp(d, -flat_part, flat_part)) * scale + 0.5;\n"
    "    return (floor(texel) + f) / source;\n"
    "}\n"
    "float3 at(float2 uv) { return image.SampleLevel(linear_clamp, uv, 0).rgb; }\n"
    /* Bloom: the light of the bright parts, blurred across (first pass) and
       then down, and added on top of the untouched picture. */
    "float bell(int i) { return exp(-i * i / 14.0); }\n"
    "float4 spread(Pixel p) : SV_Target {\n"
    "    float3 sum = 0; float total = 0;\n"
    "    for (int i = -6; i <= 6; i++) {\n"
    "        float3 c = at(p.uv + float2(i / cells.x, 0));\n"
    "        sum += c * pow(max(c.r, max(c.g, c.b)), 6) * bell(i);\n"
    "        total += bell(i);\n"
    "    }\n"
    "    return float4(sum / total, 1);\n"
    "}\n"
    "float3 bloom(float2 uv) {\n"
    "    float3 sum = 0; float total = 0;\n"
    "    for (int i = -6; i <= 6; i++) {\n"
    "        sum += spread_image.SampleLevel(linear_clamp, uv + float2(0, i / cells.y), 0).rgb * bell(i);\n"
    "        total += bell(i);\n"
    "    }\n"
    "    return sum / total;\n"
    "}\n"
    /* The phosphors of a picture tube: 1 = slot mask, 2 = aperture grille,
       3 = dot (shadow) mask. `s` is the width of one phosphor. */
    "float3 phosphors(float2 position, float s) {\n"
    "    float x = position.x / s, y = position.y / s;\n"
    "    int type = (int)mask_type;\n"
    "    if (type == 3 && fmod(floor(y / 1.3), 2) > 0.5) x += 1.5;\n"
    "    int channel = (int)fmod(floor(x), 3);\n"
    "    float3 color = float3(channel == 0, channel == 1, channel == 2);\n"
    "    float body = 1;\n"
    "    if (s >= 2) {\n"
    "        float across = abs(frac(x) - 0.5);\n"
    "        body = 1 - smoothstep(0.36, 0.50, across);\n"
    "        if (type == 1) {\n"
    "            float v = frac(y / 6 + 0.5 * fmod(floor(x / 3), 2));\n"
    "            body *= smoothstep(0.02, 0.12, v) * (1 - smoothstep(0.86, 0.96, v));\n"
    "        } else if (type == 3) {\n"
    "            float2 d = float2(across, abs(frac(y / 1.3) - 0.5) * 1.3);\n"
    "            body = 1 - smoothstep(0.42, 0.60, length(d));\n"
    "        }\n"
    "    } else if (type == 1) {\n"
    "        body = fmod(floor(y) + 2 * fmod(floor(x / 3), 2), 4) < 3 ? 1 : 0.25;\n"
    "    }\n"
    "    return color * body;\n"
    "}\n"
    "float4 pixel(Pixel p) : SV_Target {\n"
    "    float2 uv = p.uv;\n"
    "    float2 c = uv * 2 - 1;\n"
    "    if (curvature > 0) {\n"
    "        c *= 1 + curvature * float2(c.y * c.y * 0.085, c.x * c.x * 0.125);\n"
    "        if (abs(c.x) > 1 || abs(c.y) > 1) return float4(0, 0, 0, 1);\n"
    "        uv = c * 0.5 + 0.5;\n"
    "    }\n"
    "    float2 sharp = sharpen(uv);\n"
    "    float3 color = at(sharp);\n"
    "    if (scanlines > 0) {\n"
    "        float beam = cos((frac(uv.y * cells.y) - 0.5) * 6.2831853) * 0.5 + 0.5;\n"
    "        float width = dot(color, float3(0.3, 0.6, 0.1));\n"      /* bright lines bloom */
    "        beam = pow(beam, lerp(1.3, 0.6, width));\n"
    "        color *= lerp(1, lerp(0.12, 1.2, beam), scanlines);\n"
    "    }\n"
    "    if (grid > 0) {\n"
    "        float2 cell = frac(uv * cells);\n"
    "        float2 edge = smoothstep(0, 0.22, cell) * smoothstep(0, 0.22, 1 - cell);\n"
    "        color *= lerp(1, lerp(0.35, 1.12, edge.x * edge.y), grid);\n"
    "    }\n"
    "    if (mask_type > 0 && mask_strength > 0) {\n"
    "        float3 m = phosphors(p.position.xy, mask_size);\n"
    "        color *= lerp(1, m, mask_strength) * (1 + mask_strength);\n"
    "    }\n"
    "    if (glow > 0) color = 1 - (1 - saturate(color)) * (1 - saturate(max(bloom(uv) - 0.45 * color, 0) * glow * 1.8));\n"
    "    if (vignette > 0) color *= 1 - 0.38 * vignette * dot(c * c, c * c);\n"
    "    return float4(color, 1);\n"
    "}\n";

static ID3D11Device *g_device;
static ID3D11DeviceContext *g_context;
static IDXGISwapChain *g_chain;
static ID3D11RenderTargetView *g_view;
static ID3D11VertexShader *g_vertex;
static ID3D11PixelShader *g_pixel, *g_spread;
static int g_texture_height;
static ID3D11Texture2D *g_glow;
static ID3D11RenderTargetView *g_glow_target;
static ID3D11ShaderResourceView *g_glow_view;
static ID3D11SamplerState *g_sampler;
static ID3D11Buffer *g_constants;
static ID3D11Texture2D *g_texture;
static ID3D11ShaderResourceView *g_texture_view;
static int g_texture_width, g_client_width, g_client_height, g_state;    /* 1 ready, -1 failed */
static char g_capture[MAX_PATH];
static ID3D11Texture2D *g_post;                      /* HD-2D picture before the effects */
static ID3D11RenderTargetView *g_post_target;
static ID3D11ShaderResourceView *g_post_view;
static int g_post_width, g_post_height;

void Video_Capture(const char *path) {
    strncpy(g_capture, path, sizeof g_capture - 1);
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

static int create(HWND window) {
    DXGI_SWAP_CHAIN_DESC chain = { 0 };
    D3D11_SAMPLER_DESC sampler = { 0 };
    D3D11_BUFFER_DESC constants = { 64, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER };
    ID3DBlob *vertex, *pixel, *spread;
    int ok = 0;

    chain.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    chain.SampleDesc.Count = 1;
    chain.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    chain.BufferCount = 1;
    chain.OutputWindow = window;
    chain.Windowed = TRUE;
    chain.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    if (FAILED(D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, NULL, 0,
               D3D11_SDK_VERSION, &chain, &g_chain, &g_device, NULL, &g_context)))
        return 0;
    sampler.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampler.AddressU = sampler.AddressV = sampler.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.MaxLOD = D3D11_FLOAT32_MAX;
    vertex = compile("vertex", "vs_4_0");
    pixel = compile("pixel", "ps_4_0");
    spread = compile("spread", "ps_4_0");
    if (vertex && pixel && spread
        && SUCCEEDED(ID3D11Device_CreatePixelShader(g_device, ID3D10Blob_GetBufferPointer(spread),
                     ID3D10Blob_GetBufferSize(spread), NULL, &g_spread))
        && SUCCEEDED(ID3D11Device_CreateVertexShader(g_device, ID3D10Blob_GetBufferPointer(vertex),
                     ID3D10Blob_GetBufferSize(vertex), NULL, &g_vertex))
        && SUCCEEDED(ID3D11Device_CreatePixelShader(g_device, ID3D10Blob_GetBufferPointer(pixel),
                     ID3D10Blob_GetBufferSize(pixel), NULL, &g_pixel))
        && SUCCEEDED(ID3D11Device_CreateSamplerState(g_device, &sampler, &g_sampler))
        && SUCCEEDED(ID3D11Device_CreateBuffer(g_device, &constants, NULL, &g_constants)))
        ok = 1;
    if (vertex) ID3D10Blob_Release(vertex);
    if (pixel) ID3D10Blob_Release(pixel);
    if (spread) ID3D10Blob_Release(spread);
    return ok;
}

/* Back buffer and frame texture follow the window and frame sizes. */
static int resize(int client_width, int client_height, int width, int height) {
    if (client_width != g_client_width || client_height != g_client_height || !g_view) {
        ID3D11Texture2D *back = NULL;
        ID3D11DeviceContext_OMSetRenderTargets(g_context, 0, NULL, NULL);
        if (g_view) ID3D11RenderTargetView_Release(g_view);
        g_view = NULL;
        if (FAILED(IDXGISwapChain_ResizeBuffers(g_chain, 0, client_width, client_height,
                   DXGI_FORMAT_UNKNOWN, 0))
            || FAILED(IDXGISwapChain_GetBuffer(g_chain, 0, &IID_ID3D11Texture2D, (void **)&back)))
            return 0;
        ID3D11Device_CreateRenderTargetView(g_device, (ID3D11Resource *)back, NULL, &g_view);
        ID3D11Texture2D_Release(back);
        g_client_width = client_width;
        g_client_height = client_height;
    }
    if (width != g_texture_width || height != g_texture_height || !g_texture) {
        D3D11_TEXTURE2D_DESC texture = { 0 };
        g_texture_height = height;
        if (g_texture_view) ID3D11ShaderResourceView_Release(g_texture_view);
        if (g_texture) ID3D11Texture2D_Release(g_texture);
        g_texture_view = NULL;
        g_texture = NULL;
        texture.Width = width;
        texture.Height = height;
        texture.MipLevels = texture.ArraySize = 1;
        texture.Format = DXGI_FORMAT_B8G8R8X8_UNORM;
        texture.SampleDesc.Count = 1;
        texture.Usage = D3D11_USAGE_DEFAULT;
        texture.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        if (FAILED(ID3D11Device_CreateTexture2D(g_device, &texture, NULL, &g_texture))
            || FAILED(ID3D11Device_CreateShaderResourceView(g_device, (ID3D11Resource *)g_texture,
                      NULL, &g_texture_view)))
            return 0;
        /* Same size, for the horizontal half of the bloom. */
        if (g_glow_view) ID3D11ShaderResourceView_Release(g_glow_view);
        if (g_glow_target) ID3D11RenderTargetView_Release(g_glow_target);
        if (g_glow) ID3D11Texture2D_Release(g_glow);
        g_glow_view = NULL;
        g_glow_target = NULL;
        g_glow = NULL;
        texture.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        texture.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        if (FAILED(ID3D11Device_CreateTexture2D(g_device, &texture, NULL, &g_glow))
            || FAILED(ID3D11Device_CreateRenderTargetView(g_device, (ID3D11Resource *)g_glow, NULL,
                      &g_glow_target))
            || FAILED(ID3D11Device_CreateShaderResourceView(g_device, (ID3D11Resource *)g_glow, NULL,
                      &g_glow_view)))
            return 0;
        g_texture_width = width;
    }
    return g_view != NULL;
}

static void save_capture(void) {
    ID3D11Texture2D *back = NULL, *copy = NULL;
    D3D11_TEXTURE2D_DESC desc;
    D3D11_MAPPED_SUBRESOURCE map;
    FILE *f;
    unsigned y;

    if (FAILED(IDXGISwapChain_GetBuffer(g_chain, 0, &IID_ID3D11Texture2D, (void **)&back))) return;
    ID3D11Texture2D_GetDesc(back, &desc);
    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    desc.MiscFlags = 0;
    if (SUCCEEDED(ID3D11Device_CreateTexture2D(g_device, &desc, NULL, &copy))) {
        ID3D11DeviceContext_CopyResource(g_context, (ID3D11Resource *)copy, (ID3D11Resource *)back);
        if (SUCCEEDED(ID3D11DeviceContext_Map(g_context, (ID3D11Resource *)copy, 0, D3D11_MAP_READ, 0, &map))) {
            if ((f = fopen(g_capture, "wb")) != NULL) {
                BITMAPFILEHEADER file = { 0x4D42 };
                BITMAPINFOHEADER info = { sizeof info };
                info.biWidth = desc.Width;
                info.biHeight = -(LONG)desc.Height;
                info.biPlanes = 1;
                info.biBitCount = 32;
                file.bfOffBits = sizeof file + sizeof info;
                file.bfSize = file.bfOffBits + desc.Width * desc.Height * 4;
                fwrite(&file, sizeof file, 1, f);
                fwrite(&info, sizeof info, 1, f);
                for (y = 0; y < desc.Height; y++)
                    fwrite((const char *)map.pData + y * map.RowPitch, 4, desc.Width, f);
                fclose(f);
            }
            ID3D11DeviceContext_Unmap(g_context, (ID3D11Resource *)copy, 0);
        }
        ID3D11Texture2D_Release(copy);
    }
    ID3D11Texture2D_Release(back);
}

void Video_Shutdown(void) {
    if (g_context) ID3D11DeviceContext_ClearState(g_context);
    HD2D_Release();
    if (g_post_view) ID3D11ShaderResourceView_Release(g_post_view);
    if (g_post_target) ID3D11RenderTargetView_Release(g_post_target);
    if (g_post) ID3D11Texture2D_Release(g_post);
    g_post_view = NULL;
    g_post_target = NULL;
    g_post = NULL;
    g_post_width = g_post_height = 0;
#define DROP(object, type) if (object) { type##_Release(object); object = NULL; }
    DROP(g_texture_view, ID3D11ShaderResourceView)
    DROP(g_texture, ID3D11Texture2D)
    DROP(g_view, ID3D11RenderTargetView)
    DROP(g_glow_view, ID3D11ShaderResourceView)
    DROP(g_glow_target, ID3D11RenderTargetView)
    DROP(g_glow, ID3D11Texture2D)
    DROP(g_spread, ID3D11PixelShader)
    DROP(g_vertex, ID3D11VertexShader)
    DROP(g_pixel, ID3D11PixelShader)
    DROP(g_sampler, ID3D11SamplerState)
    DROP(g_constants, ID3D11Buffer)
    DROP(g_chain, IDXGISwapChain)
    DROP(g_context, ID3D11DeviceContext)
    DROP(g_device, ID3D11Device)
#undef DROP
    g_texture_width = g_client_width = g_client_height = g_state = 0;
}

static int g_cells_w, g_cells_h;

void Video_SetCells(int width, int height) { g_cells_w = width; g_cells_h = height; }

int Video_Present(HWND window, const unsigned *frame, int width, int height,
                  const RECT *area, const VideoSettings *s) {
    const float black[4] = { 0, 0, 0, 1 };
    D3D11_VIEWPORT viewport = { 0 };
    float settings[16] = { 0 };
    RECT client;

    if (g_state < 0) return 0;
    if (!g_state) g_state = create(window) ? 1 : -1;
    if (g_state < 0) return 0;
    GetClientRect(window, &client);
    if (client.right <= 0 || client.bottom <= 0) return 1;      /* minimised */
    if (!resize(client.right, client.bottom, width, height)) {
        g_state = -1;
        return 0;
    }

    ID3D11DeviceContext_UpdateSubresource(g_context, (ID3D11Resource *)g_texture, 0, NULL,
                                          frame, width * 4, 0);
    settings[0] = (float)width;
    settings[1] = (float)height;
    settings[2] = (float)(area->right - area->left);
    settings[3] = (float)(area->bottom - area->top);
    settings[4] = s->scanlines / 100.0f;
    settings[5] = (float)s->mask;
    settings[6] = s->mask_strength / 100.0f;
    /* Automatic size grows with the screen: three phosphors per game pixel or less. */
    settings[7] = (float)(s->mask_size ? s->mask_size
                          : settings[3] / (g_cells_h ? g_cells_h : height) >= 10
                            ? (int)(settings[3] / (g_cells_h ? g_cells_h : height) / 5) : 1);
    settings[8] = s->curvature / 100.0f;
    settings[9] = s->vignette / 100.0f;
    settings[10] = s->softness / 100.0f;
    settings[11] = s->glow / 100.0f;
    settings[12] = s->grid / 100.0f;
    settings[13] = (float)(g_cells_w ? g_cells_w : width);
    settings[14] = (float)(g_cells_h ? g_cells_h : height);
    ID3D11DeviceContext_UpdateSubresource(g_context, (ID3D11Resource *)g_constants, 0, NULL, settings, 0, 0);

    viewport.MaxDepth = 1;
    ID3D11DeviceContext_IASetPrimitiveTopology(g_context, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D11DeviceContext_VSSetShader(g_context, g_vertex, NULL, 0);
    ID3D11DeviceContext_PSSetSamplers(g_context, 0, 1, &g_sampler);
    ID3D11DeviceContext_PSSetConstantBuffers(g_context, 0, 1, &g_constants);
    {
        ID3D11ShaderResourceView *views[2] = { g_texture_view, NULL };
        ID3D11DeviceContext_PSSetShaderResources(g_context, 0, 2, views);
        if (s->glow) {
            viewport.Width = (float)width;
            viewport.Height = (float)height;
            ID3D11DeviceContext_OMSetRenderTargets(g_context, 1, &g_glow_target, NULL);
            ID3D11DeviceContext_RSSetViewports(g_context, 1, &viewport);
            ID3D11DeviceContext_PSSetShader(g_context, g_spread, NULL, 0);
            ID3D11DeviceContext_Draw(g_context, 3, 0);
        }
        viewport.TopLeftX = (float)area->left;
        viewport.TopLeftY = (float)area->top;
        viewport.Width = settings[2];
        viewport.Height = settings[3];
        ID3D11DeviceContext_OMSetRenderTargets(g_context, 1, &g_view, NULL);
        ID3D11DeviceContext_ClearRenderTargetView(g_context, g_view, black);
        ID3D11DeviceContext_RSSetViewports(g_context, 1, &viewport);
        views[1] = g_glow_view;
        ID3D11DeviceContext_PSSetShaderResources(g_context, 0, 2, views);
        ID3D11DeviceContext_PSSetShader(g_context, g_pixel, NULL, 0);
        ID3D11DeviceContext_Draw(g_context, 3, 0);
    }
    if (g_capture[0]) {
        save_capture();
        g_capture[0] = 0;
    }
    IDXGISwapChain_Present(g_chain, 0, 0);
    return 1;
}

static int post_target(int width, int height) {
    D3D11_TEXTURE2D_DESC desc = { 0 };
    if (width == g_post_width && height == g_post_height) return 1;
    if (g_post_view) ID3D11ShaderResourceView_Release(g_post_view);
    if (g_post_target) ID3D11RenderTargetView_Release(g_post_target);
    if (g_post) ID3D11Texture2D_Release(g_post);
    g_post_view = NULL;
    g_post_target = NULL;
    g_post = NULL;
    g_post_width = g_post_height = 0;
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
    if (FAILED(ID3D11Device_CreateTexture2D(g_device, &desc, NULL, &g_post))
        || FAILED(ID3D11Device_CreateRenderTargetView(g_device, (ID3D11Resource *)g_post, NULL, &g_post_target))
        || FAILED(ID3D11Device_CreateShaderResourceView(g_device, (ID3D11Resource *)g_post, NULL, &g_post_view)))
        return 0;
    g_post_width = width;
    g_post_height = height;
    return 1;
}

/* Scanlines, mask, curvature and so on over a finished picture. */
static void screen_effects(const RECT *area, int frame_width, const VideoSettings *s) {
    const float black[4] = { 0, 0, 0, 1 };
    D3D11_VIEWPORT viewport = { 0 };
    ID3D11ShaderResourceView *views[2] = { NULL, NULL };
    float settings[16] = { 0 };

    settings[0] = settings[2] = (float)(area->right - area->left);
    settings[1] = settings[3] = (float)(area->bottom - area->top);
    settings[4] = s->scanlines / 100.0f;
    settings[5] = (float)s->mask;
    settings[6] = s->mask_strength / 100.0f;
    settings[7] = (float)(s->mask_size ? s->mask_size
                          : settings[3] / 200 >= 10 ? (int)(settings[3] / 1000) : 1);
    settings[8] = s->curvature / 100.0f;
    settings[9] = s->vignette / 100.0f;
    settings[12] = s->grid / 100.0f;
    settings[13] = (float)frame_width;
    settings[14] = 200;
    ID3D11DeviceContext_UpdateSubresource(g_context, (ID3D11Resource *)g_constants, 0, NULL, settings, 0, 0);
    viewport.TopLeftX = (float)area->left;
    viewport.TopLeftY = (float)area->top;
    viewport.Width = settings[2];
    viewport.Height = settings[3];
    viewport.MaxDepth = 1;
    ID3D11DeviceContext_OMSetRenderTargets(g_context, 1, &g_view, NULL);
    ID3D11DeviceContext_ClearRenderTargetView(g_context, g_view, black);
    ID3D11DeviceContext_RSSetViewports(g_context, 1, &viewport);
    ID3D11DeviceContext_IASetInputLayout(g_context, NULL);
    ID3D11DeviceContext_IASetPrimitiveTopology(g_context, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D11DeviceContext_VSSetShader(g_context, g_vertex, NULL, 0);
    ID3D11DeviceContext_PSSetShader(g_context, g_pixel, NULL, 0);
    ID3D11DeviceContext_PSSetSamplers(g_context, 0, 1, &g_sampler);
    ID3D11DeviceContext_PSSetConstantBuffers(g_context, 0, 1, &g_constants);
    views[0] = g_post_view;
    ID3D11DeviceContext_PSSetShaderResources(g_context, 0, 2, views);
    ID3D11DeviceContext_Draw(g_context, 3, 0);
    views[0] = NULL;
    ID3D11DeviceContext_PSSetShaderResources(g_context, 0, 1, views);
}

int Video_PresentScene(HWND window, const Scene *scene, const SceneLook *look,
                       const unsigned *palette, const unsigned *ui, const RECT *area,
                       const VideoSettings *s) {
    RECT client;
    int effects = s->scanlines || (s->mask && s->mask_strength) || s->curvature || s->vignette || s->grid;
    if (g_state < 0) return 0;
    if (!g_state) g_state = create(window) ? 1 : -1;
    if (g_state < 0) return 0;
    GetClientRect(window, &client);
    if (client.right <= 0 || client.bottom <= 0) return 1;
    if (!resize(client.right, client.bottom, scene->width, 200)) {
        g_state = -1;
        return 0;
    }
    if (effects && post_target(area->right - area->left, area->bottom - area->top)) {
        RECT whole;
        SetRect(&whole, 0, 0, g_post_width, g_post_height);
        if (!HD2D_Draw(g_device, g_context, g_post_target, &whole, scene, look, palette, ui)) return 0;
        screen_effects(area, scene->width, s);
    } else if (!HD2D_Draw(g_device, g_context, g_view, area, scene, look, palette, ui)) {
        return 0;
    }
    if (g_capture[0]) {
        save_capture();
        g_capture[0] = 0;
    }
    IDXGISwapChain_Present(g_chain, 0, 0);
    return 1;
}
