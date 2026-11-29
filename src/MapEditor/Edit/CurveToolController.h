#pragma once

#include "ToolController.h"

namespace slade
{
namespace gl::draw2d {
	class CurveToolOverlay;
} // namespace gl::draw2d

namespace mapeditor
{
class MapEditContext;
class LineSplit;

class CurveToolController: public ToolController
{
public:
	explicit CurveToolController(MapEditContext &context);

	void begin();
	void apply();
	void cancel();

	bool onKeyBindPress(string_view name) override;
private:
	MapEditContext *context_;

	std::unique_ptr<gl::draw2d::CurveToolOverlay> view_;
};
} // namespace slade::mapeditor
} // namespace slade
