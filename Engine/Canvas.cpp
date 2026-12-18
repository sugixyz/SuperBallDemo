#include "Canvas.h"
#include"../Engine/Direct3D.h"
#include"UI.h"

Canvas::Canvas()
{
	uiList_.clear();
}

Canvas::~Canvas()
{
}

void Canvas::ClearCanvas()
{
	for (UI* ui : uiList_)
	{
		ui->Release();
		delete ui;
	}

	uiList_.clear();
}

void Canvas::DrawUI()
{
	Direct3D::SetDepthBafferWriteEnable(false);

	for (UI* ui : uiList_)
	{
		ui->Draw();
	}

	Direct3D::SetDepthBafferWriteEnable(true);
}

void Canvas::AddUI(UI* ui)
{
	if (ui == nullptr)return;

	ui->Initialize();
	uiList_.push_back(ui);
}
