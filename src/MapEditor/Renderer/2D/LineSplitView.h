#pragma once

#include "ToolOverlay.h"

namespace slade
{

	namespace mapeditor {
		class MapEditContext;
	} // namespace mapeditor
namespace gl
{
	namespace draw2d
	{
		struct Context;

		class LineSplitView: public ToolOverlay
		{
		public:
			LineSplitView(mapeditor::MapEditContext &context);
			void drawOverlay(Context& dc) const override;
		private:
			slade::mapeditor::MapEditContext *context_;
		};
	} // namespace draw2d
} // namespace gl
} // namespace slade
