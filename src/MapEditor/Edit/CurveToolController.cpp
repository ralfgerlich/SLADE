
// -----------------------------------------------------------------------------
// SLADE - It's a Doom Editor
// Copyright(C) 2008 - 2026 Simon Judd
// Copyright(C) 2026 Ralf Gerlich
//
// Email:       sirjuddington@gmail.com
// Web:         http://slade.mancubus.net
// Filename:    CurveToolController.cpp
// Description: Map Editor mode controller for the curve tool
//
// This program is free software; you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the Free
// Software Foundation; either version 2 of the License, or (at your option)
// any later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
// FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
// more details.
//
// You should have received a copy of the GNU General Public License along with
// this program; if not, write to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA  02110 - 1301, USA.
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
//
// Includes
//
// -----------------------------------------------------------------------------
#include "Main.h"
#include "CurveTool.h"
#include "CurveToolController.h"
#include "Input.h"
#include "General/KeyBind.h"
#include "MapEditor/ItemSelection.h"
#include "MapEditor/MapEditContext.h"
#include "MapEditor/Renderer/Renderer.h"
#include "MapEditor/Renderer/2D/CurveToolOverlay.h"

using namespace slade;
using namespace mapeditor;


// -----------------------------------------------------------------------------
//
// CurveToolController Class Functions
//
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// CurveToolController constructor
// -----------------------------------------------------------------------------
CurveToolController::CurveToolController(MapEditContext &context):
	context_(&context),
	view_(std::make_unique<gl::draw2d::CurveToolOverlay>(context))
{
}

// -----------------------------------------------------------------------------
// Begin operation
// -----------------------------------------------------------------------------
void CurveToolController::begin()
{
	ItemSelection &selection = context_->selection();
	std::vector<MapLine*> lines = selection.selectedLines();

	if (lines.empty()) {
		// Nothing selected to process -> do not enter line split mode
		return;
	}
	
	context_->curveTool().begin(lines);

	// Setup state
	context_->input().setToolController(this);
	context_->renderer().setToolOverlay(view_.get());

	// Setup help text
	auto key_accept = KeyBind::bind("map_edit_accept").keysAsString();
	auto key_cancel = KeyBind::bind("map_edit_cancel").keysAsString();
	context_->setFeatureHelp(
		{ "Curve Tool",
			fmt::format("{} = Accept", key_accept),
			fmt::format("{} = Cancel", key_cancel),
		});
}

// -----------------------------------------------------------------------------
// Apply the splits
// -----------------------------------------------------------------------------
void CurveToolController::apply()
{
	// Apply the splits
	context_->curveTool().apply_splits();

	context_->renderer().clearToolOverlay();

	// Clear feature help text
	context_->setFeatureHelp({});

}

// -----------------------------------------------------------------------------
// Cancel operation
// -----------------------------------------------------------------------------
void CurveToolController::cancel()
{
	// TODO: Actually cancel the operation via the model
	context_->renderer().clearToolOverlay();

	// Clear feature help text
	context_->setFeatureHelp({});
}

// -----------------------------------------------------------------------------
// Handle key press
// -----------------------------------------------------------------------------
bool CurveToolController::onKeyBindPress(string_view name)
{
	// Accept line draw
	if (name == "map_edit_accept")
	{
		context_->input().setMouseState(Input::MouseState::Normal);
		apply();
	}

	// Cancel line draw
	else if (name == "map_edit_cancel")
	{
		context_->input().setMouseState(Input::MouseState::Normal);
		cancel();
	}

	return ToolController::onKeyBindPress(name);
}
