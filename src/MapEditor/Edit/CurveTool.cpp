// -----------------------------------------------------------------------------
// SLADE - It's a Doom Editor
// Copyright(C) 2008 - 2026 Simon Judd
// Copyright(C) 2026 Ralf Gerlich
//
// Email:       sirjuddington@gmail.com
// Web:         http://slade.mancubus.net
// Filename:    CurveTool.cpp
// Description: Map Editor curve tool implementation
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
#include "MapEditor/MapEditContext.h"
#include "Utility/MathStuff.h"
#include "SLADEMap/SLADEMap.h"
#include "SLADEMap/MapObject/MapLine.h"

using namespace slade;
using namespace mapeditor;


// -----------------------------------------------------------------------------
//
// Variables
//
// -----------------------------------------------------------------------------
DCVAR(Bool, curve_circular, false, CVar::Flag::Save, "Create circular curves")
DCVAR(Bool, curve_flip, false, CVar::Flag::Save, "Flip curvature direction to back side")
DCVAR(Int, curve_split_count, 5, CVar::Flag::Save, "Number of splits per line for curves")
DCVAR(Float, curve_distance, 16, CVar::Flag::Save, "Maximum distance of curve from the line")
DCVAR(Float, curve_angle, 90, CVar::Flag::Save, "Angle between curve ends in degrees")


// -----------------------------------------------------------------------------
//
// CurveTool Class Functions
//
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Begin applying a curve to a line
// -----------------------------------------------------------------------------
void CurveTool::begin(std::vector<MapLine*> lines)
{
	lines_ = lines;

	// Pre-calculate the current curves
	recalculate_curves();
}

// -----------------------------------------------------------------------------
// Applys the splits and resets the operation
// -----------------------------------------------------------------------------
void CurveTool::apply_splits()
{
	std::size_t nLines = lines_.size();

	for (std::size_t i = 0; i < nLines; i++)
	{
		auto line = lines_[i];
		auto curve = curves_[i];

		// Create the actual line
		std::vector<Vec2d> points;
		points.push_back(line_start(line));
		points.insert(points.end(), curve.begin(), curve.end());
		points.push_back(line_end(line));
		context_->map().createPolyline(points);
	}

	lines_.clear();
}

// -----------------------------------------------------------------------------
// Cancel the line splitting operation
// -----------------------------------------------------------------------------
void CurveTool::cancel()
{
	lines_.clear();
}


// -----------------------------------------------------------------------------
// Calculate the curve points
// -----------------------------------------------------------------------------
void CurveTool::recalculate_curves()
{
	curves_.clear();

	for (MapLine *line: lines_)
	{
		Curve curve_points;

		calculate_curve(curve_points, line);

		curves_.push_back(curve_points);
	}
}

// -----------------------------------------------------------------------------
// Get the start point of the line (considers flipping)
// -----------------------------------------------------------------------------
Vec2d CurveTool::line_start(const MapLine* line) const
{
	return (curve_flip ? line->end() :  line->start());
}

// -----------------------------------------------------------------------------
// Get the end point of the line (considers flipping)
// -----------------------------------------------------------------------------
Vec2d CurveTool::line_end(const MapLine* line) const
{
	return (curve_flip ? line->start() :  line->end());
}


// -----------------------------------------------------------------------------
// Calculate curve points for a single curve
// -----------------------------------------------------------------------------
void CurveTool::calculate_curve(Curve &curve_points, MapLine *line)
{
	const Vec2d start = line_start(line);
	const Vec2d end = line_end(line);

	// Vector along the line
	const Vec2d xvec = end - start;
	// The front side of a line in DOOM is turned CCW from the line direction
	const Vec2d yvec = Vec2d(xvec.y, -xvec.x);
	const double xlength = glm::length(xvec);

	const double half_angle = curve_angle * slade::math::PI / 180.0 / 2.0;
	// Semi-axes in x- and y-direction
	const double semi_x = xlength / (2*sin(half_angle));
	const double semi_y = (
		curve_circular
		? semi_x
		: curve_distance / (1-cos(half_angle))
	);

	// X-Axis vector
	const Vec2d xvec_ellipse = xvec * semi_x / xlength;
	const Vec2d yvec_ellipse = yvec * semi_y / xlength;

	// Center of the ellipse
	const Vec2d center = (start + end) / 2.0 - yvec_ellipse * cos(half_angle);

	// Generate the points
	const double angle_step = 2*half_angle/(1+curve_split_count);
	double angle = -half_angle + angle_step;
	
	curve_points.push_back(start);
	for (unsigned i = 0; i < curve_split_count; i++)
	{
		curve_points.push_back(center + xvec_ellipse * sin(angle) + yvec_ellipse * cos(angle));
		angle += angle_step;
	}
	curve_points.push_back(end);
}
