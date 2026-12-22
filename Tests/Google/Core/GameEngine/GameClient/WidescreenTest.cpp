#include "PreRTS.h"

#include "GameClient/Widescreen.h"

#include <gtest/gtest.h>

namespace
{
const Real FieldOfView = DEG_TO_RADF(50.0f);

Real getVerticalTangent(Real displayWidth, Real displayHeight)
{
	const Real scale = widescreen::getViewWidthScale(displayWidth, displayHeight);
	return tan(widescreen::widenFieldOfView(FieldOfView, scale) * 0.5f) * displayHeight / displayWidth;
}
}

TEST(WidescreenTest, KeepsFieldOfViewOnOriginalAndNarrowDisplays)
{
	EXPECT_EQ(widescreen::getViewWidthScale(800, 600), 1.0f);
	EXPECT_EQ(widescreen::getViewWidthScale(1280, 1024), 1.0f);
	EXPECT_EQ(widescreen::getViewWidthScale(0, 0), 1.0f);
	EXPECT_EQ(widescreen::widenFieldOfView(FieldOfView, 1.0f), FieldOfView);
}

TEST(WidescreenTest, PreservesVerticalFieldOfViewOnWideDisplays)
{
	const Real expected = getVerticalTangent(800, 600);
	EXPECT_NEAR(getVerticalTangent(1920, 1080), expected, 1e-4f);
	EXPECT_NEAR(getVerticalTangent(1920, 1200), expected, 1e-4f);
	EXPECT_NEAR(getVerticalTangent(3440, 1440), expected, 1e-4f);
}

TEST(WidescreenTest, LimitsFieldOfViewBeyondMaxAspect)
{
	EXPECT_NEAR(widescreen::getViewWidthScale(5120, 1440), widescreen::MaxViewAspect / widescreen::BaseAspect, 1e-4f);
}

TEST(WidescreenTest, StretchesUIByDefault)
{
	const widescreen::UITransform transform = widescreen::getUITransform(1920, 1080, 800, 600, FALSE);
	EXPECT_FLOAT_EQ(transform.scaleX, 2.4f);
	EXPECT_FLOAT_EQ(transform.scaleY, 1.8f);
	EXPECT_EQ(transform.offsetX, 0.0f);
}

TEST(WidescreenTest, CentersProportionalUIOnWideDisplays)
{
	const widescreen::UITransform transform = widescreen::getUITransform(1920, 1080, 800, 600, TRUE);
	EXPECT_FLOAT_EQ(transform.scaleX, 1.8f);
	EXPECT_FLOAT_EQ(transform.scaleY, 1.8f);
	EXPECT_EQ(transform.offsetX, 240.0f);
}

TEST(WidescreenTest, FillsDisplayWithProportionalUIOnNarrowDisplays)
{
	const widescreen::UITransform transform = widescreen::getUITransform(1280, 1024, 800, 600, TRUE);
	EXPECT_FLOAT_EQ(transform.scaleX, 1.6f);
	EXPECT_EQ(transform.offsetX, 0.0f);
}
