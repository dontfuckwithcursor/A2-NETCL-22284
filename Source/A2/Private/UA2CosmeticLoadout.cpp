// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453e1e10): owned function CHANGED since CL 22284 (0x14535fa80); re-reconstruct from the 31419 binary
// NOTE: Done: ctor (0x1453e1e10) and all 7 UFUNCTIONs (impls 0x1453fa7f0/b80/ba0, 0x145416530/130/150/170).
// NOTE: Shipping getters/setters index the arrays by enum value without bounds checks; kept as plain indexing.
#include "UA2CosmeticLoadout.h"

// ctor 0x1453e1e10: default constructor.
UA2CosmeticLoadout::UA2CosmeticLoadout()
{
	MaterialVec4Params.Init(FVector4f(0.f, 0.f, 0.f, 1.f), 4);
	MaterialVec2Params.SetNum(2);
	MaterialScalarParams.SetNumZeroed(4);
	MaterialVec4Params[0] = FVector4f(1.f, 1.f, 1.f, 1.f);
	MaterialVec4Params[1] = FVector4f(0.3f, 0.3f, 0.3f, 0.f);
	MaterialVec4Params[2] = FVector4f(0.75f, 0.75f, 0.75f, 0.f);
	MaterialVec4Params[3] = FVector4f(0.5f, 0.5f, 0.5f, 0.f);
	MaterialVec2Params[0] = FVector2D::ZeroVector;
	MaterialVec2Params[1] = FVector2D::ZeroVector;
	MaterialScalarParams[0] = 0.f;
	MaterialScalarParams[1] = 0.f;
	MaterialScalarParams[2] = 0.f;
	MaterialScalarParams[3] = 0.f;
}

// native thunk 0x145314210
// impl 0x1453fa7f0
float UA2CosmeticLoadout::GetMaterialScalarParameter(EA2CosmeticMaterialScalarParam InParamName) const
{
	return MaterialScalarParams[(uint8)InParamName];
}

// native thunk 0x1453142a0
// impl 0x1453fa800
FVector2D UA2CosmeticLoadout::GetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param InParamName) const
{
	return MaterialVec2Params[(uint8)InParamName];
}

// native thunk 0x145314340
// impl 0x1453fa820
FVector4f UA2CosmeticLoadout::GetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param InParamName) const
{
	return MaterialVec4Params[(uint8)InParamName];
}

// native thunk 0x145315730
// impl 0x145416530
void UA2CosmeticLoadout::SetMaterialScalarParameter(EA2CosmeticMaterialScalarParam InParamName, float InScalarParam)
{
	MaterialScalarParams[(uint8)InParamName] = InScalarParam;
}

// native thunk 0x145315800
// impl 0x145416540
void UA2CosmeticLoadout::SetMaterialVector2Parameter(EA2CosmeticMaterialVec2Param InParamName, const FVector2D& InVectorParam)
{
	MaterialVec2Params[(uint8)InParamName] = InVectorParam;
}

// native thunk 0x1453158e0
// impl 0x145416560
void UA2CosmeticLoadout::SetMaterialVector4Parameter(EA2CosmeticMaterialVec4Param InParamName, const FVector4f& InVectorParam)
{
	MaterialVec4Params[(uint8)InParamName] = InVectorParam;
}

// native thunk 0x1453159c0
// impl 0x145416580
void UA2CosmeticLoadout::SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param InParamName, const FLinearColor& InLinearColorParam)
{
	MaterialVec4Params[(uint8)InParamName] = FVector4f(InLinearColorParam.R, InLinearColorParam.G, InLinearColorParam.B, InLinearColorParam.A);
}
