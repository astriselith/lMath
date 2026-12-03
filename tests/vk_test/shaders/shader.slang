// ============================================================
// Uniform Buffer Object — binding inferido (0)
// ============================================================

struct UniformBufferObject
{
    float4x4 model;
    float4x4 view;
    float4x4 proj;
};

ConstantBuffer<UniformBufferObject> ubo;

// ============================================================
// Vertex stage
// ============================================================

struct VSInput
{
    float3 position : POSITION;
    float3 color : COLOR0;
};

struct VSOutput
{
    float4 position : SV_Position;
    float3 color : COLOR0;
};

[shader("vertex")]
VSOutput vertexMain(VSInput input)
{
    VSOutput output;

    float4 localPos = float4(input.position, 1.0);
    float4 worldPos = mul(ubo.model, localPos);
    float4 viewPos = mul(ubo.view, worldPos);
    output.position = mul(ubo.proj, viewPos);

    output.color = input.color;
    return output;
}

// ============================================================
// Fragment stage
// ============================================================

[shader("fragment")]
float4 fragmentMain(VSOutput input) : SV_Target
{
    return float4(input.color, 1.0);
}
