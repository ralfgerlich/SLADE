#pragma once

namespace slade::mapeditor
{
class MapEditContext;

class CurveTool
{
public:
	typedef std::vector<Vec2d> Curve;

	explicit CurveTool(MapEditContext& context) : context_(&context) {}

	void begin(std::vector<MapLine*> lines);
	void apply_splits();
	void cancel();

	const std::vector<MapLine*>& lines() const { return lines_; }
	const std::vector<Curve>& curves() const { return curves_; }

	Vec2d line_start(const MapLine* line) const;
	Vec2d line_end(const MapLine* line) const;
private:
	MapEditContext* 		context_;

	// lines to process
	std::vector<MapLine*>	lines_;

	// Pre-calculated curves
	std::vector<Curve>      curves_;

	void recalculate_curves();

	void calculate_curve(Curve &curve_points, MapLine *line);
};
} // namespace slade::mapeditor
