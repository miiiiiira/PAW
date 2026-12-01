#include "Table.h"

#include "../../Object.h"
#include "../../Component/Graphics/Render3D.h"

Table::Table()
{
}

Table::~Table()
{
}

void Table::Init(void)
{
	// 座標の設定
	transform_ = owner_->AddComponent<Transform>();
	transform_->scale_ = { 1.0f,1.0f,1.0f };

	// 3Dモデル設定
	render3D_ = owner_->AddComponent<Render3D>();
	render3D_->Init();
	render3D_->SetModel(modelPath_);
}

void Table::Update(void)
{
}

#ifdef _DEBUG
void Table::Draw3D(void)
{
	// 球描画
	DrawSphere3D(transform_->pos_, TABLE_RADIUS, 12, 0xff0000, 0xff0000,false);
}
#endif // _DEBUG

void Table::SetParam(VECTOR pos, VECTOR scale)
{
	// 指定の値をセット
	transform_->pos_ = pos;

	transform_->scale_ = scale;
	MV1SetScale(render3D_->GetModel(), scale);
}
