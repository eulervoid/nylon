/*
 *  LookAndFeel.cpp
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "wcas_layout.h"
#include "BinaryData.h"

wcas::LookAndFeel::LookAndFeel()
{
    initializeWaveLookups();

    triangle.startNewSubPath (0, 0);
    triangle.lineTo (1, 0);
    triangle.lineTo (.5f, .866f);
    triangle.closeSubPath();

    setColour (Base::backgroundColourId, Colours::transparentBlack);
    setColour (Base::backgroundHighlightedColourId, Colours::green);
    setColour (Base::outlineColourId, Colours::transparentBlack);

    setColour (PopupMenu::backgroundColourId, Colour (0xFF212121));
    setColour (PopupMenu::highlightedBackgroundColourId, Colour (0xFF2E2E2E));
    setColour (PopupMenu::textColourId, Colour (0xFFA8A8A8));
    setColour (PopupMenu::highlightedTextColourId, Colour (0xFFA8A8A8));
}

void wcas::LookAndFeel::drawBase (Graphics& g, Base& base)
{
    // draw background
    int colourId = 0;
    if (base.isClickable() && base.isMouseButtonDown (true))
        colourId = base.isColourSpecified (wcas::Base::backgroundHighlightedColourId) ? wcas::Base::backgroundHighlightedColourId : wcas::Base::backgroundColourId;
    else
        colourId = base.isActiveInGroup() ? wcas::Base::backgroundHighlightedColourId : wcas::Base::backgroundColourId;

    if (base.isColourSpecified (colourId))
    {
        auto bounds = base.getLocalBounds().toFloat();
        float radius = getProperty (base, Base::cornerRadius, 0);

        g.setColour (base.findColour (colourId));

        if (radius == -1)
        {
            auto w = bounds.getWidth();
            auto h = bounds.getHeight();
            g.fillRoundedRectangle (bounds, (w > h) ? (h / 2) : (w / 2));
        }
        else if (radius > 0)
            g.fillRoundedRectangle (bounds, radius);
        else
            g.fillAll();
    }
}

void wcas::LookAndFeel::drawBaseOverChildren (Graphics& g, wcas::Base& base)
{
    // draw borders
    if (base.getProperties().contains (Identifier (std::to_string (Base::border))))
    {
        auto borderProperty = getProperty (base, Base::border, var (Array<var> { 0, 0, 0, 0 }));
        auto borderArray = borderProperty.getArray();
        auto vector = std::vector<int> (borderArray->begin(), borderArray->end());
        auto border = wcas::makeFourSided (vector);

        auto b = base.getLocalBounds().toFloat();
        g.setColour (base.findColour (wcas::Base::ColourIds::outlineColourId));
        g.fillRect (b.removeFromLeft (border[0]));
        g.fillRect (b.removeFromRight (border[1]));
        g.fillRect (b.removeFromTop (border[2]));
        g.fillRect (b.removeFromBottom (border[3]));
    }
}

void wcas::LookAndFeel::drawBezierView (Graphics& g, wcas::BezierView& bezierView)
{
    auto pathColour = bezierView.findColour (BezierView::ColourIds::pathColourId);
    float inbetweenThickness = getProperty (bezierView, BezierView::SizeIds::inbetweenThickness, 0);
    float morphedThickness = getProperty (bezierView, BezierView::SizeIds::morphThickness, 0);
    auto& left = bezierView.getLeft();
    auto& right = bezierView.getRight();
    auto lp = left.getAllViewPoints();
    auto rp = right.getAllViewPoints();

    jassert (lp.size() == rp.size());

    // draw all inbetween forms
    g.setColour (pathColour.withAlpha (.05f));
    int formsInbetween = bezierView.getRenderDetail() == RenderDetail::low ? 5 : 30;

    for (int i = 1; i < formsInbetween; i++)
        drawBezierPath (g, wcas::bezier::morphPoints (lp, rp, i / static_cast<float> (formsInbetween)), inbetweenThickness);

    // draw modulated morphed form
    if (bezierView.shouldDrawModulation())
    {
        g.setColour (pathColour.withAlpha (.2f));
        drawBezierPath (g, wcas::bezier::morphPoints (lp, rp, bezierView.getModulatedMorph()), morphedThickness);
    }

    // draw morphed form
    g.setColour (bezierView.getViewMode() == BezierView::morphView ? pathColour : pathColour.withAlpha (0.1f));
    drawBezierPath (g, wcas::bezier::morphPoints (lp, rp, bezierView.getMorph()), morphedThickness);
}

void wcas::LookAndFeel::drawBezierForm (Graphics& g, wcas::BezierForm& bezierForm)
{
    auto handleColour = bezierForm.findColour (BezierForm::ColourIds::handleColourId);
    auto handleThickness = getProperty (bezierForm, BezierForm::SizeIds::handleThickness, 0);
    auto pathColour = bezierForm.findColour (BezierForm::ColourIds::pathColourId);
    auto formThickness = getProperty (bezierForm, BezierForm::SizeIds::formThickness, 0);
    auto& nodes = bezierForm.getNodes();

    // draw node connection between handles
    g.setColour (handleColour);
    for (auto& node : nodes)
    {
        if (!node->isActive() || !node->isSelected())
            continue;

        g.drawLine ({ node->getViewLeftPos(), node->getViewKnotPos() }, handleThickness);
        g.drawLine ({ node->getViewKnotPos(), node->getViewRightPos() }, handleThickness);
    }

    // draw path outline
    auto colour = bezierForm.isActive() ? pathColour.withAlpha (.5f) : pathColour.withAlpha (.1f);
    g.setColour (colour);
    g.strokePath (bezierForm.createViewPath(), PathStrokeType (formThickness));
}

void wcas::LookAndFeel::drawHandle (Graphics& g, wcas::Handle& handle)
{
    auto colour = handle.isColourSpecified (Handle::handleColourId) ? handle.findColour (Handle::handleColourId) : Colours::white;
    g.setColour (colour);
    fillCircle (g, handle.getLocalBounds().getCentre().toFloat(), 8);
}

void wcas::LookAndFeel::drawBezierPath (Graphics& g,
    const std::vector<juce::Point<float>>& bezierPoints,
    const float thickness)
{
    if (bezierPoints.empty())
        return;

    Path p;
    p.startNewSubPath (bezierPoints[1]);
    p.preallocateSpace (static_cast<int> (bezierPoints.size() / 3 * 7)); // see documentation for function.
    for (int i = 2; i < bezierPoints.size(); i += 3)
    {
        if (i + 1 == bezierPoints.size())
            p.cubicTo (bezierPoints[i], bezierPoints[0], bezierPoints[1]);
        else
            p.cubicTo (bezierPoints[i], bezierPoints[i + 1], bezierPoints[i + 2]);
    }

    g.strokePath (p, PathStrokeType (thickness));
}

void wcas::LookAndFeel::drawFilterEditor (Graphics& g, wcas::FilterEditor& filterEditor)
{
    auto freqNorm = filterEditor.getFrequency();
    auto resNorm = filterEditor.getResonance();
    auto freqModNorm = filterEditor.getFrequencyModulated();
    auto resModNorm = filterEditor.getResonanceModulated();
    auto type = filterEditor.getType();
    auto slope = filterEditor.getSlope();
    auto b = filterEditor.getPaddedBounds().toFloat();

    // draw background
    g.setColour (filterEditor.findColour (FilterEditor::ColourIds::backgroundMarkerColourId));
    g.drawLine (b.proportionOfWidth (freqNorm), b.getY(), b.proportionOfWidth (freqNorm), b.getBottom(), 1);

    // draw filtercurve
    g.saveState();
    g.reduceClipRegion (filterEditor.getPaddedBounds());

    // modulated curve
    if (filterEditor.shouldDrawModulation())
    {
        g.setColour (filterEditor.findColour (FilterEditor::ColourIds::pathColourId).withAlpha (0.2f));
        drawFilterPath (g, b, freqModNorm, resModNorm, type, slope, 2);
    }

    // regular curve
    g.setColour (filterEditor.findColour (FilterEditor::ColourIds::pathColourId));
    drawFilterPath (g, b, freqNorm, resNorm, type, slope, 2);

    g.restoreState();
}

void wcas::LookAndFeel::drawFilterPath (Graphics& g,
    const juce::Rectangle<float>& bounds,
    float normalizedFrequency,
    float normalizedResonance,
    FilterType type,
    FilterSlope slope,
    float thickness)
{
    juce::Point<float> a, b, br, cl, c, cr, dl, d;

    a.setXY (-1, 1);

    auto riseOffset = (slope == FilterSlope::db12) ? -0.3f : -0.24f;
    b.setXY (riseOffset, 1);
    br.setXY (-0.05f, 1);

    auto steepness = (slope == FilterSlope::db12) ? juce::Point<float> { 0.06f, 0.8f } : juce::Point<float> { 0.02f, 1 };
    c.setXY (0, normalizedResonance * 1.8f);
    cl.setXY (c.getX() - steepness.getX(), c.getY() + steepness.getY());
    cr.setXY (c.getX() + steepness.getX(), c.getY() - steepness.getY());

    auto fallOffset = (slope == FilterSlope::db12) ? 0.3f : 0.12f;
    d.setXY (c.getX() + fallOffset, -2.f);
    dl.setXY (d.getX() - 0.05f, d.getY());

    // draw path
    Path p;
    p.startNewSubPath (a);
    p.lineTo (b);
    p.cubicTo (br, cl, c);
    p.cubicTo (cr, dl, d);

    auto typeScale = type == FilterType::lowpass ? 1 : -1;
    auto scale = AffineTransform::scale (bounds.getWidth() * typeScale, -bounds.getHeight() * 0.5f);
    auto translate = AffineTransform::translation (bounds.getX() + bounds.getWidth() * normalizedFrequency, bounds.getY() + bounds.getHeight());
    auto transform = scale.followedBy (translate);

    g.strokePath (p, PathStrokeType (thickness), transform);
}

void wcas::LookAndFeel::drawChorusEditor (Graphics& g, wcas::ChorusEditor& chorusEditor)
{
    // parameters
    float depth = chorusEditor.getDepth();

    // style
    float thickness = getProperty (chorusEditor, ChorusEditor::SizeIds::thickness, 2);
    auto pathColour = chorusEditor.findColour (ChorusEditor::ColourIds::pathColourId);
    auto bgColour = chorusEditor.findColour (ChorusEditor::ColourIds::backgroundMarkerColourId);

    // create view division.
    auto bounds = chorusEditor.getPaddedBounds().toFloat();
    auto headerBounds = bounds;
    auto bodyBounds = headerBounds.removeFromBottom (bounds.getHeight() * 0.85f);
    auto waveBounds = bodyBounds.reduced ((1 - depth) * bounds.getWidth() / 2.f, 0);

    // draw background
    g.setColour (bgColour);
    g.drawLine (wcas::rect::verticalCenterLine (bounds), 1);
    g.drawLine (wcas::rect::leftEdge (waveBounds), 1);
    g.drawLine (wcas::rect::rightEdge (waveBounds), 1);

    // draw regular waveform
    g.setColour (pathColour);
    drawChorusWaveform (g, waveBounds, 1, chorusEditor.getAnimationPhase(), thickness);

    // draw header
    auto wavePosition = std::sin (-2 * MathConstants<float>::pi * chorusEditor.getAnimationPhase()) * 0.5f + 0.5f; // calculate sinewave with animationphase and normalize it.
    auto headerOffset = waveBounds.getX() + waveBounds.proportionOfWidth (wavePosition);
    drawChorusHeader (g, headerBounds, headerOffset, pathColour);
}

void wcas::LookAndFeel::drawChorusWaveform (Graphics& g,
    const juce::Rectangle<float>& bounds,
    const float hz,
    const float phase,
    const float thickness)
{
    auto detail = hz / 500.f;
    auto waveform = getWaveform (Wave::sine, hz, phase, detail);
    auto rotate = AffineTransform::rotation (MathConstants<float>::pi / 2.f, .5f, .5f);
    auto scale = AffineTransform::scale (bounds.getWidth() * 0.5f, bounds.getHeight());
    auto translate = AffineTransform::translation (bounds.getX(), bounds.getY());

    waveform.applyTransform (rotate.followedBy (scale).followedBy (translate));
    g.strokePath (waveform, PathStrokeType (thickness, PathStrokeType::mitered, PathStrokeType::rounded));
}

void wcas::LookAndFeel::drawChorusHeader (Graphics& g,
    const juce::Rectangle<float>& bounds,
    const float offsetPosition,
    const Colour& colour)
{
    auto spacing = 25.f;
    auto tapeTop = bounds;
    auto tapeBottom = tapeTop.removeFromBottom (tapeTop.getHeight() * 0.5f);
    auto topTapeLine = wcas::rect::verticalCenterLine (tapeTop);
    auto bottomTapeLine = Line<float> ({ offsetPosition, tapeBottom.getY() }, { offsetPosition, tapeBottom.getBottom() });

    auto moveLineAndDraw = [] (Line<float> line, float offset, float min, float max, Graphics& g, float thickness) {
        while (line.getStartX() >= min and line.getStartX() <= max)
        {
            line.applyTransform (AffineTransform::translation (offset, 0));
            g.drawLine (line, thickness);
        }
    };

    // draw tickmarks
    g.setColour (colour.withAlpha (.5f));
    moveLineAndDraw (topTapeLine, -spacing, tapeTop.getX(), tapeTop.getRight(), g, 1);
    moveLineAndDraw (topTapeLine, spacing, tapeTop.getX(), tapeTop.getRight(), g, 1);
    moveLineAndDraw (bottomTapeLine, -spacing, tapeBottom.getX(), tapeBottom.getRight(), g, 1);
    moveLineAndDraw (bottomTapeLine, spacing, tapeBottom.getX(), tapeBottom.getRight(), g, 1);

    // draw sound wave marker
    g.setColour (colour);
    g.drawLine (topTapeLine, 4);
    g.drawLine (bottomTapeLine, 4);
}

void wcas::LookAndFeel::drawDelayEditor (Graphics& g, wcas::DelayEditor& delayEditor)
{
    // parameter
    float timeL = delayEditor.getTimeL();
    float timeR = delayEditor.getTimeR();
    float feedback = delayEditor.getFeedback();

    // style
    auto thickness = getProperty (delayEditor, DelayEditor::SizeIds::thickness, 2);
    auto gap = getProperty (delayEditor, DelayEditor::SizeIds::gap, 5);
    auto pathColour = delayEditor.findColour (DelayEditor::ColourIds::pathColourId);
    auto bgColour = delayEditor.findColour (DelayEditor::ColourIds::backgroundMarkerColourId);
    auto stroke = PathStrokeType (thickness, PathStrokeType::mitered, PathStrokeType::rounded);

    // divisions
    auto bounds = delayEditor.getPaddedBounds().toFloat();

    // draw delay
    if (delayEditor.isLinked())
    {
        // draw regular delay
        g.setColour (pathColour);
        drawDelayPath (g, bounds, timeL, feedback, thickness, DelayDrawing::centered);
    }
    else
    {
        auto bl = bounds;
        auto br = bl.removeFromRight (bl.getWidth() / 2.f);
        bl.removeFromRight (gap);
        br.removeFromLeft (gap);

        // draw background marker
        g.setColour (bgColour);
        g.drawVerticalLine (bounds.toNearestInt().getCentreX(), bounds.getY(), bounds.getBottom());

        // draw regular delay
        g.setColour (pathColour);
        drawDelayPath (g, bl, timeL, feedback, thickness, DelayDrawing::rightAligned);
        drawDelayPath (g, br, timeR, feedback, thickness, DelayDrawing::leftAligned);
    }
}

void wcas::LookAndFeel::drawDelayPath (Graphics& g,
    const juce::Rectangle<float>& b,
    float time,
    float feedback,
    float lineWidth,
    DelayDrawing drawMode)
{
    auto distance = lineWidth * 2 + time * b.getHeight() / 8.0f;
    auto y = b.getBottom() - lineWidth * 0.5f;
    auto w = drawMode == DelayDrawing::centered ? b.getWidth() * 0.5f : b.getWidth();
    Path p;

    while (y > 0 && roundToIntAccurate (w) > 1)
    {
        switch (drawMode)
        {
            case DelayDrawing::centered:
                p.startNewSubPath (b.getCentreX() - w, y);
                p.lineTo (b.getCentreX() + w, y);
                break;
            case DelayDrawing::leftAligned:
                p.startNewSubPath (b.getX(), y);
                p.lineTo (b.getX() + w, y);
                break;
            case DelayDrawing::rightAligned:
                p.startNewSubPath (b.getRight(), y);
                p.lineTo (b.getRight() - w, y);
                break;
        }

        y -= distance;
        w = sqrt (sqrt (w)) + (w - sqrt (sqrt (w))) * feedback;
    }

    g.strokePath (p, PathStrokeType (lineWidth, PathStrokeType::mitered, PathStrokeType::rounded));
}

void wcas::LookAndFeel::drawRoutingView (Graphics& g, wcas::RoutingView& routingView)
{
    auto b = routingView.getPaddedBounds().toFloat();
    auto numLines = 5;
    auto lineHeight = routingView.getLineHeight();
    auto spacing = (b.getHeight() - (numLines * lineHeight)) / static_cast<float> (numLines - 1);
    float pointSize = getProperty (routingView, RoutingView::SizeIds::node, 8);
    float connSize = getProperty (routingView, RoutingView::SizeIds::connection, 2);

    auto oscLine = b.removeFromTop (lineHeight);
    b.removeFromTop (spacing);
    auto filterLine = b.removeFromTop (lineHeight);
    b.removeFromTop (spacing);
    auto ampLine = b.removeFromTop (lineHeight);
    b.removeFromTop (spacing);
    auto effectLine = b.removeFromTop (lineHeight);
    b.removeFromTop (spacing);
    auto outLine = b.removeFromTop (lineHeight).removeFromTop (lineHeight / 2.f);

    auto oscA = oscLine.removeFromLeft (lineHeight).getCentre();
    auto oscB = oscLine.removeFromRight (lineHeight).getCentre();
    auto filterA = filterLine.removeFromLeft (lineHeight).getCentre();
    auto filterB = filterLine.removeFromRight (lineHeight).getCentre();
    auto ampA = ampLine.removeFromLeft (lineHeight).getCentre();
    auto ampB = ampLine.removeFromRight (lineHeight).getCentre();
    auto ampMix = juce::Point<float> (ampLine.getCentre().getX(), ampLine.getBottom());
    float effectTextWidth = effectLine.getWidth() * .35f;
    effectLine.removeFromLeft (effectTextWidth);
    effectLine.removeFromRight (effectTextWidth);
    auto effectA = effectLine.toFloat().removeFromLeft (lineHeight).getCentre();
    auto effectB = effectLine.toFloat().removeFromRight (lineHeight).getCentre();
    auto out = outLine.getCentre();

    auto oscAFilterA = makeLinePath (oscA, filterA);
    auto oscAFilterB = makeLinePath (oscA, filterB);
    auto oscBFilterA = makeLinePath (oscB, filterA);
    auto oscBFilterB = makeLinePath (oscB, filterB);
    auto filterAfilterB = makeLinePath (filterA, filterB);
    auto filterAampA = makeLinePath (filterA, ampA);
    auto filterBampB = makeLinePath (filterB, ampB);
    auto ampAampMix = makeLinePath (ampA, ampMix);
    auto ampBampMix = makeLinePath (ampB, ampMix);
    auto effectAeffectB = makeLinePath (effectA, effectB);

    Path ampEffect;
    ampEffect.startNewSubPath (ampMix);
    ampEffect.lineTo (ampMix.getX(), ampMix.getY() + (effectA.getY() - ampMix.getY()) * .33f);
    ampEffect.lineTo (effectA.getX(), ampMix.getY() + (effectA.getY() - ampMix.getY()) * .66f);
    ampEffect.lineTo (effectA);

    Path effectOut;
    effectOut.startNewSubPath (effectB);
    effectOut.lineTo (effectB.getX(), effectB.getY() + (out.getY() - effectB.getY()) * .33f);
    effectOut.lineTo (out.getX(), effectB.getY() + (out.getY() - effectB.getY()) * .66f);
    effectOut.lineTo (out);

    // draw off connections
    g.setColour (routingView.findColour (RoutingView::ColourIds::pathOffColourId));
    g.drawLine ({ oscA, filterA }, connSize);
    g.drawLine ({ oscB, filterB }, connSize);
    g.drawLine ({ oscA, filterB }, connSize);
    g.drawLine ({ oscB, filterA }, connSize);
    g.drawLine ({ filterA, ampA }, connSize);
    g.drawLine ({ filterB, ampB }, connSize);
    g.drawLine ({ ampA, ampMix }, connSize);
    g.drawLine ({ ampB, ampMix }, connSize);
    g.drawLine ({ effectA, effectB }, connSize);
    g.strokePath (ampEffect, PathStrokeType (connSize));
    g.strokePath (effectOut, PathStrokeType (connSize));

    // generate moving paths
    auto renderDetail = routingView.getRenderDetail();
    float dashOff = getProperty (routingView, RoutingView::SizeIds::dashOff, 10);
    if (renderDetail == RenderDetail::low)
        dashOff *= 2;
    float progress = routingView.getProgress();

    oscAFilterA = dotPath (oscAFilterA, progress * dashOff, dashOff, routingView.getConnOscAFilterA() * connSize);
    oscBFilterA = dotPath (oscBFilterA, progress * dashOff, dashOff, routingView.getConnOscBFilterA() * connSize);
    oscBFilterB = dotPath (oscBFilterB, progress * dashOff, dashOff, routingView.getConnOscBFilterB() * connSize);
    oscAFilterB = dotPath (oscAFilterB, progress * dashOff, dashOff, routingView.getConnOscAFilterB() * connSize);
    filterAampA = dotPath (filterAampA, progress * dashOff, dashOff, routingView.getConnFilterAAmpA() * connSize);
    filterBampB = dotPath (filterBampB, progress * dashOff, dashOff, routingView.getConnFilterBAmpB() * connSize);
    ampAampMix = dotPath (ampAampMix, progress * dashOff, dashOff, routingView.getConnAmpAAmpMix() * connSize);
    ampBampMix = dotPath (ampBampMix, progress * dashOff, dashOff, routingView.getConnAmpBAmpMix() * connSize);
    ampEffect = dotPath (ampEffect, progress * dashOff, dashOff, routingView.getConnAmpsEffectA() * connSize);
    effectAeffectB = dotPath (effectAeffectB, progress * dashOff, dashOff, routingView.getConnEffectAEffectB() * connSize);
    effectOut = dotPath (effectOut, progress * dashOff, dashOff, routingView.getConnEffectBOut() * connSize);

    // draw on connections
    g.setColour (routingView.findColour (RoutingView::ColourIds::pathOnColourId));
    g.fillPath (oscAFilterA);
    g.fillPath (oscAFilterB);
    g.fillPath (oscBFilterA);
    g.fillPath (oscBFilterB);
    g.fillPath (filterAampA);
    g.fillPath (filterBampB);
    g.fillPath (ampAampMix);
    g.fillPath (ampBampMix);
    g.fillPath (ampEffect);
    g.fillPath (effectAeffectB);
    g.fillPath (effectOut);

    // draw nodes
    g.setColour (routingView.findColour (RoutingView::ColourIds::pathOffColourId));
    fillCircle (g, ampMix, pointSize * .75f);

    g.setColour (routingView.findColour (RoutingView::ColourIds::pathOnColourId));
    fillCircle (g, out, pointSize * .75f);
}

void wcas::LookAndFeel::drawAdsrEditor (Graphics& g, wcas::AdsrEditor& adsrEditor)
{
    auto b = adsrEditor.getPaddedBounds();
    auto pa = adsrEditor.getPadA().handle.getBounds().getCentre();
    auto pb = adsrEditor.getPadB().handle.getBounds().getCentre();
    auto pc = adsrEditor.getPadC().handle.getBounds().getCentre();
    float thickness = getProperty (adsrEditor, AdsrEditor::SizeIds::thickness, 2);
    auto bgColour = adsrEditor.findColour (AdsrEditor::ColourIds::backgroundMarkerColourId);
    auto curve = adsrEditor.getCurve();

    // draw the background markers.
    // They are the vertical dark lines that mark the position of a handle
    g.setColour (bgColour);
    g.drawVerticalLine (b.getX(), b.getY(), b.getBottom());
    g.drawVerticalLine (pa.getX(), b.getY(), b.getBottom());
    g.drawVerticalLine (pb.getX(), b.getY(), b.getBottom());
    g.drawVerticalLine (pc.getX(), b.getY(), b.getBottom());
    g.drawVerticalLine (b.getRight(), b.getY(), b.getBottom());

    // Draw the envelope. This is a stylised version of how the envelope actually works.
    auto paf = pa.toFloat();
    auto pbf = pb.toFloat();
    auto pcf = pc.toFloat();
    auto bl = b.getBottomLeft().toFloat();
    auto br = b.getBottomRight().toFloat();

    // These points are used to determine the curviness of the envelope.
    Line<float> c1, c2, c3;
    if (curve > 0)
    {
        c1 = Line<float> (Line<float> (bl, paf).findNearestPointTo ({ bl.getX(), paf.getY() }), { bl.getX(), paf.getY() });
        c2 = Line<float> (Line<float> (paf, pbf).findNearestPointTo ({ paf.getX(), pbf.getY() }), { paf.getX(), pbf.getY() });
        c3 = Line<float> (Line<float> (pcf, br).findNearestPointTo ({ pcf.getX(), br.getY() }), { pcf.getX(), br.getY() });
    }
    else
    {
        c1 = Line<float> (Line<float> (paf, bl).findNearestPointTo ({ paf.getX(), bl.getY() }), { paf.getX(), bl.getY() });
        c2 = Line<float> (Line<float> (pbf, paf).findNearestPointTo ({ pbf.getX(), paf.getY() }), { pbf.getX(), paf.getY() });
        c3 = Line<float> (Line<float> (br, pcf).findNearestPointTo ({ br.getX(), pcf.getY() }), { br.getX(), pcf.getY() });
    }

    curve = std::fabs (curve);
    Path p;
    p.startNewSubPath (bl);
    p.quadraticTo (c1.getPointAlongLineProportionally (curve), paf);
    p.quadraticTo (c2.getPointAlongLineProportionally (curve), pbf);
    p.lineTo (pcf);
    p.quadraticTo (c3.getPointAlongLineProportionally (curve), br);

    g.setColour (getModulatorColourLight (adsrEditor, adsrEditor.getModulatorId()));
    g.strokePath (p, PathStrokeType (thickness));
}

void wcas::LookAndFeel::drawLfoEditor (Graphics& g, wcas::LfoEditor& lfoEditor)
{
    auto frequency = lfoEditor.getFrequency();
    auto phase = lfoEditor.getPhase();
    auto delay = lfoEditor.getDelay();
    auto waveType = lfoEditor.getWaveType();
    auto modColour = getModulatorColourLight (lfoEditor, lfoEditor.getModulatorId());
    auto b = lfoEditor.getPaddedBounds().toFloat();
    auto strokeType = PathStrokeType (getProperty (lfoEditor, LfoEditor::thickness, 2), PathStrokeType::mitered, PathStrokeType::rounded);
    auto delayFunc = [delay] (float x) { if(x > delay || delay == 0.f) return 1.f; else return std::pow(x / delay, 2.0f); };

    // draw delay bounds
    Path dbA;
    dbA.startNewSubPath (0, 0);
    for (float x = 0.f; x <= delay; x += .01f)
        dbA.lineTo (x, delayFunc (x));
    Path dbB (dbA);

    g.setColour (lfoEditor.findColour (LfoEditor::ColourIds::backgroundMarkerColourId));
    g.strokePath (dbA, PathStrokeType (1), AffineTransform::scale (b.getWidth(), b.getHeight() / 2.f).translated (b.getRelativePoint (0.f, .5f)));
    g.strokePath (dbB, PathStrokeType (1), AffineTransform::scale (b.getWidth(), -b.getHeight() / 2.f).translated (b.getRelativePoint (0.f, .5f)));

    // draw wave
    auto wave = getWaveform (waveType, frequency, phase, .01f, delayFunc);
    g.setColour (modColour);
    g.strokePath (wave, strokeType, AffineTransform::scale (b.getWidth(), -b.getHeight() / 2.f).translated (b.getRelativePoint (0.f, .5f)));

    // draw delay handle
    g.setColour (modColour);
    g.drawLine ({ b.getRelativePoint (delay, 0.f), b.getRelativePoint (delay, 1.f) });
}

void wcas::LookAndFeel::drawOscilloscope (Graphics& g, wcas::Oscilloscope& oscilloscope)
{
    auto b = oscilloscope.getPaddedBounds().toFloat();
    auto& wavetable = oscilloscope.getWavetablePath();
    auto scaling = AffineTransform::scale (b.getWidth(), b.getHeight() * 0.5f * oscilloscope.getZoom());
    auto translation = AffineTransform::translation (b.getX(), b.getY() + b.getHeight() * 0.5f);

    g.setColour (Colours::black.withAlpha (0.3f));
    g.drawLine (wcas::rect::horizontalCenterLine (b));

    // draw path
    g.setColour (Colours::white.withAlpha (0.5f));
    g.strokePath (wavetable, PathStrokeType (1), scaling.followedBy (translation));
}

void wcas::LookAndFeel::drawKnob (Graphics& g, wcas::Knob& knob)
{
    switch (knob.getType())
    {
        case wcas::Knob::rotary:
        case wcas::Knob::rotaryCentered:
            drawRotary (g, knob);
            break;
        case wcas::Knob::faderVertical:
        case wcas::Knob::faderVerticalWithHandle:
        case wcas::Knob::faderHorizontal:
        case wcas::Knob::faderHorizontalWithHandle:
            drawFader (g, knob);
            break;
    }

    if (knob.getEditor().isVisible())
    {
        g.setColour (knob.findColour (Slider::ColourIds::textBoxBackgroundColourId));
        g.fillRoundedRectangle (knob.getEditor().getBounds().toFloat(), 2.0f);
    }
}

void wcas::LookAndFeel::drawRotary (Graphics& g, wcas::Knob& knob)
{
    // general stuff
    std::array<float, 2> angles = { { 3.787f, 8.777f } };
    float thickness = getProperty (knob, Knob::thickness, 2);
    float sizeTriangle = 2.f * thickness;
    auto knobBounds = knob.getContentBounds().toFloat().reduced (sizeTriangle + thickness);
    auto triangleBounds = knob.getContentBounds().toFloat().removeFromTop (sizeTriangle);
    auto b = wcas::rect::center (wcas::rect::square (knobBounds), knobBounds);
    auto stroke = PathStrokeType (thickness, PathStrokeType::mitered, PathStrokeType::rounded);
    auto modStroke = PathStrokeType (1.5f, PathStrokeType::mitered, PathStrokeType::rounded);

    // if slider is stepped draw tickmarks
    g.setColour (knob.findColour (Slider::ColourIds::rotarySliderOutlineColourId));
    if (knob.getValueSlider().isStepping())
    {
        auto numberOfTicks = knob.getValueSlider().getNumberOfTicks();
        auto step = (angles[1] - angles[0]) / (numberOfTicks - 1);
        auto r = b.getWidth() / 2.f + thickness * 2;

        for (int i = 0; i < numberOfTicks; i++)
        {
            float angle = angles[0] - (MathConstants<float>::pi / 2.f) + step * i;
            juce::Point<float> tick (b.getCentre().toFloat() + juce::Point<float> (std::cos (angle), std::sin (angle)) * r);
            fillCircle (g, tick, thickness);
        }
    }

    // draw knob background to mask
    drawKnobArc (g, b, angles, stroke, knob.findColour (Slider::ColourIds::rotarySliderOutlineColourId));

    // draw knob value
    auto& valueKnob = knob.getValueSlider();
    auto type = knob.getType();
    auto value = static_cast<float> (valueKnob.getValue());
    auto drawValue = (type == Knob::Type::rotary) ? value : value - .5f;
    auto min = static_cast<float> (valueKnob.getMinimum());
    auto max = static_cast<float> (valueKnob.getMaximum());
    auto start = (type == Knob::Type::rotary) ? min : (max - min) / 2.f;
    auto drawAngles = getKnobAngles (min, max, start, drawValue, angles[0], angles[1], FaustPluginParameter::ModType::UNSIGNED);
    drawKnobArc (g, b, drawAngles, stroke, knob.findColour (Slider::ColourIds::rotarySliderFillColourId));

    // draw triangle for centered knob
    if (type == Knob::rotaryCentered)
    {
        g.setColour (knob.findColour (Slider::ColourIds::rotarySliderFillColourId));
        g.fillPath (triangle, triangle.getTransformToScaleToFit (triangleBounds.toFloat(), true));
    }

    // draw modulations
    for (auto& modSlot : knob.getModulationSlots())
    {
        if (!modSlot.isUsed())
            continue;

        b.reduce (4, 4);

        auto modId = modSlot.getModId();
        auto modValue = modSlot.getModAmount();
        auto modType = modSlot.getModType();
        auto modAngles = getKnobAngles (min, max, value, modValue, angles[0], angles[1], modType);
        auto mouseBounds = modSlot.getMouseBounds().toFloat();
        auto colour = (modSlot.getSlider().isEnabled()) ? getModulatorColourLight (knob, modId) : getModulatorColourDark (knob, modId);
        drawKnobArc (g, b, modAngles, modStroke, colour, true);

        // draw mpe icon.
        g.setColour (colour);
        if (modId >= 7)
        {
            juce::Rectangle<float> mpeBounds (0, 0, 10, 10);
            mpeBounds = wcas::rect::center (mpeBounds, b);
            int mpeIdx = modId - 7;
            auto&& icons = knob.getMpeIcons();
            if (mpeIdx >= 0 && mpeIdx < icons.size())
                g.strokePath (icons[mpeIdx], PathStrokeType (1), icons[mpeIdx].getTransformToScaleToFit (mpeBounds.toFloat(), true));
        }

        // draw interaction indicator
        g.setColour (colour);
        if (knob.isMouseOverOrDragging (true))
            fillCircle (g, mouseBounds.getCentre(), 4);
    }
}

void wcas::LookAndFeel::drawFader (Graphics& g, wcas::Knob& knob)
{
    // general stuff
    auto type = knob.getType();
    bool isVertical = type == Knob::Type::faderVertical || type == Knob::Type::faderVerticalWithHandle;
    auto thickness = static_cast<float> (getProperty (knob, Knob::thickness, 2));
    auto b = knob.getContentBounds().toFloat();
    auto stroke = PathStrokeType (thickness);
    auto modStroke = PathStrokeType (1.5f, PathStrokeType::JointStyle::mitered, PathStrokeType::EndCapStyle::rounded);
    auto& slider = knob.getValueSlider();
    auto knobValue = static_cast<float> (slider.getValue());

    // offset to never show empty fader when in stepping mode
    if (slider.isStepping())
        knobValue += 1.0f / slider.getNumberOfTicks();

    auto knobPos = isVertical ? b.getY() + wcas::rect::relativeToHeight (b, 1 - knobValue) : b.getX() + wcas::rect::relativeToWidth (b, knobValue);

    // calculate base lines
    auto centerLine = isVertical ? wcas::rect::verticalCenterLine (b) : wcas::rect::horizontalCenterLine (b);
    centerLine = centerLine.withShortenedStart (thickness / 2.0f).withShortenedEnd (thickness / 2.0f);

    // draw modulations
    g.saveState();
    g.reduceClipRegion (b.toNearestInt());
    auto& modulationSlots = knob.getModulationSlots();
    for (int idx = 0; idx < modulationSlots.size(); idx++)
    {
        auto& modulationSlot = modulationSlots[idx];
        if (!modulationSlot.isUsed())
            continue;

        auto mouseBounds = modulationSlot.getMouseBounds();
        auto modId = modulationSlot.getModId();
        auto modValue = modulationSlot.getModAmount();
        auto modType = modulationSlot.getModType();
        auto bidirectional = (modType == FaustPluginParameter::ModType::SIGNED);
        auto translation = (idx == 0) ? -thickness * 2 : thickness * 2; // draw modulation lines as copy of center line

        // actual drawing
        Line<float> modLine;
        if (isVertical)
        {
            float x = centerLine.getStartX() + translation;
            float startY = bidirectional ? knobPos + wcas::rect::relativeToHeight (b, modValue) : knobPos;
            float endY = knobPos - wcas::rect::relativeToHeight (b, modValue);
            modLine.setStart (x, startY);
            modLine.setEnd (x, endY);
        }
        else
        {
            float y = centerLine.getStartY() + translation;
            float startX = bidirectional ? knobPos - wcas::rect::relativeToWidth (b, modValue) : knobPos;
            float endX = knobPos + wcas::rect::relativeToWidth (b, modValue);
            modLine.setStart (startX, y);
            modLine.setEnd (endX, y);
        }

        auto colour = (modulationSlot.getSlider().isEnabled()) ? getModulatorColourLight (knob, modId) : getModulatorColourDark (knob, modId);
        g.setColour (colour);
        g.strokePath (wcas::path::lineToPath (modLine), PathStrokeType (2, PathStrokeType::JointStyle::mitered, PathStrokeType::EndCapStyle::rounded));

        // draw mpe icon.
        if (knob.isMouseOverOrDragging (true))
        {
            g.setColour (colour);

            if (modId >= 7)
            {
                juce::Rectangle<float> mpeBounds (0, 0, 9, 9);

                if (isVertical && idx == 0)
                    mpeBounds = wcas::rect::alignTop (mpeBounds, modulationSlot.getMouseBounds().toFloat());
                else if (isVertical && idx == 1)
                    mpeBounds = wcas::rect::alignBottom (mpeBounds, modulationSlot.getMouseBounds().toFloat());
                else if (idx == 0)
                    mpeBounds = wcas::rect::alignLeft (mpeBounds, modulationSlot.getMouseBounds().toFloat());
                else if (idx == 1)
                    mpeBounds = wcas::rect::alignRight (mpeBounds, modulationSlot.getMouseBounds().toFloat());

                mpeBounds.reduce (1, 1);

                int mpeIdx = modId - 7;
                auto&& icons = knob.getMpeIcons();
                if (mpeIdx >= 0 && mpeIdx < icons.size())
                    g.strokePath (icons[mpeIdx], PathStrokeType (1), icons[mpeIdx].getTransformToScaleToFit (mpeBounds, true));
            }
            else if (isVertical && idx == 0)
                fillCircle (g, wcas::rect::top (mouseBounds).toFloat().translated (0, 2), 4);
            else if (isVertical && idx == 1)
                fillCircle (g, wcas::rect::bottom (mouseBounds).toFloat().translated (0, -2), 4);
            else if (idx == 0)
                fillCircle (g, wcas::rect::left (mouseBounds).toFloat().translated (2, 0), 4);
            else if (idx == 1)
                fillCircle (g, wcas::rect::right (mouseBounds).toFloat().translated (-2, 0), 4);
        }
    }
    g.restoreState();

    // draw tick marks if fader is stepped
    if (knob.getValueSlider().isStepping())
    {
        g.saveState();

        auto numberOfTicks = knob.getValueSlider().getNumberOfTicks();
        auto step = (isVertical ? b.getHeight() : b.getWidth()) / static_cast<float> (numberOfTicks);
        auto start = b.getBottom() - step;

        for (int i = 1; i < numberOfTicks; i++)
        {
            juce::Rectangle<float> exclude { b.getCentreX() - thickness, start - thickness, thickness * 2, thickness };
            g.excludeClipRegion (exclude.toNearestInt());
            start -= step;
        }
    }

    // draw background skeleton
    auto bgPath = wcas::path::lineToPath (centerLine);
    g.setColour (knob.findColour (Slider::ColourIds::rotarySliderOutlineColourId));
    g.strokePath (bgPath, PathStrokeType (thickness, PathStrokeType::JointStyle::mitered, PathStrokeType::EndCapStyle::rounded));

    // draw knob value indicator
    g.setColour (knob.findColour (Slider::ColourIds::rotarySliderFillColourId));
    Line<float> valueLine;
    if (type == Knob::Type::faderHorizontalWithHandle)
    {
        auto tmpLine = Line<float> { centerLine.getStart(), centerLine.getPointAlongLineProportionally (knobValue) };
        auto distStart = tmpLine.getLength() - 10;
        auto distEnd = tmpLine.getLength() + 10;

        if (distStart <= 0)
            distStart = 0;

        if (distEnd > centerLine.getLength())
            distEnd = centerLine.getLength();

        valueLine = Line<float> { centerLine.getPointAlongLine (distStart), centerLine.getPointAlongLine (distEnd) };
    }
    else
    {
        valueLine = Line<float> { centerLine.getStart(), centerLine.getPointAlongLineProportionally (knobValue) };
    }

    g.strokePath (wcas::path::lineToPath (valueLine), PathStrokeType (thickness, PathStrokeType::JointStyle::mitered, PathStrokeType::EndCapStyle::rounded));

    // remove context clipping
    if (knob.getValueSlider().isStepping())
        g.restoreState();
}

std::array<float, 2> wcas::LookAndFeel::getKnobAngles (float minValue,
    float maxValue,
    float startValue,
    float proportion,
    float minAngle,
    float maxAngle,
    FaustPluginParameter::ModType modType)
{
    auto size = proportion * (maxValue - minValue);
    auto toValue = startValue + size;
    auto fromValue = (modType == FaustPluginParameter::ModType::SIGNED) ? startValue - size : startValue;
    auto startAngle = wcas::map (fromValue, minValue, maxValue, minAngle, maxAngle);
    auto endAngle = wcas::map (toValue, minValue, maxValue, minAngle, maxAngle);

    return { startAngle, endAngle };
}

void wcas::LookAndFeel::drawKnobArc (Graphics& g, juce::Rectangle<float> in, std::array<float, 2> angles, PathStrokeType strokeType, Colour colour, bool preventInvisible)
{
    // Prevents arc that are not visible.
    // Even a zero-length arc should at least be visible to the user.
    if (preventInvisible && (angles[0] - angles[1]) < .06f)
    {
        angles[0] -= .03f;
        angles[1] += .03f;
    }

    Path bgPath;
    bgPath.addArc (in.getX(), in.getY(), in.getWidth(), in.getHeight(), angles[0], angles[1], true);
    g.setColour (colour);
    g.strokePath (bgPath, strokeType);
}

void wcas::LookAndFeel::drawTextLabel (Graphics& g, wcas::Label& label)
{
    label.getLabel().setColour (juce::Label::ColourIds::textColourId, label.isActiveInGroup() ? label.findColour (juce::Label::ColourIds::textColourId) : label.findColour (wcas::Label::ColourIds::textInactiveColourId));
}

void wcas::LookAndFeel::drawModulatorIcon (Graphics& g, wcas::ModulatorIcon& modulatorIcon)
{
    auto bounds = modulatorIcon.getPaddedBounds().toFloat();
    int thickness = getProperty (modulatorIcon, ModulatorIcon::thickness, 2);
    auto iconBounds = bounds.reduced (thickness);
    auto path = modulatorIcon.getIcon();
    auto pathStyle = PathStrokeType (thickness, PathStrokeType::mitered, PathStrokeType::EndCapStyle::rounded);

    path.applyTransform (path.getTransformToScaleToFit (iconBounds.toFloat(), true, Justification::centred));
    g.setColour (modulatorIcon.findColour (ModulatorIcon::unfinishedColourId));
    g.strokePath (path, pathStyle);

    // draw animation progress
    auto progressPoint = path.getPointAlongPath (path.getLength() * modulatorIcon.getProgress());
    g.reduceClipRegion (g.getClipBounds().withRight (static_cast<int> (std::roundf (progressPoint.getX()))));
    g.setColour (modulatorIcon.findColour (ModulatorIcon::progressColourId));
    g.strokePath (path, pathStyle);
}

void wcas::LookAndFeel::drawIconChoice (Graphics& g, wcas::IconChoice& iconChoice)
{
    auto b = iconChoice.getContentBounds();
    auto p = iconChoice.getCurrentPath();

    if (iconChoice.isColourSpecified (IconChoice::ColourIds::fillColourId))
    {
        g.setColour (iconChoice.findColour (IconChoice::ColourIds::fillColourId));
        g.fillPath (p, p.getTransformToScaleToFit (b.toFloat(), true, iconChoice.getAlign()));
    }

    if (iconChoice.isColourSpecified (IconChoice::ColourIds::strokeColourId))
    {
        g.setColour (iconChoice.findColour (IconChoice::ColourIds::strokeColourId));
        g.strokePath (p, PathStrokeType (getProperty (iconChoice, IconChoice::stroke, 1)), p.getTransformToScaleToFit (b.toFloat(), true, iconChoice.getAlign()));
    }
}

Colour wcas::LookAndFeel::getModulatorColourLight (Component& component, int modId)
{
    switch (modId)
    {
        case 1:
            return component.findColour (Layout::ColourIds::modulator1LightId, true);
        case 2:
            return component.findColour (Layout::ColourIds::modulator2LightId, true);
        case 3:
            return component.findColour (Layout::ColourIds::modulator3LightId, true);
        case 4:
            return component.findColour (Layout::ColourIds::modulator4LightId, true);
        case 5:
            return component.findColour (Layout::ColourIds::modulator5LightId, true);
        case 6:
            return component.findColour (Layout::ColourIds::modulator6LightId, true);
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            return component.findColour (Layout::ColourIds::mpeLightId, true);
        default:
            return Colours::white;
    }
}

Colour wcas::LookAndFeel::getModulatorColourDark (Component& component, int modId)
{
    switch (modId)
    {
        case 1:
            return component.findColour (Layout::ColourIds::modulator1DarkId, true);
        case 2:
            return component.findColour (Layout::ColourIds::modulator2DarkId, true);
        case 3:
            return component.findColour (Layout::ColourIds::modulator3DarkId, true);
        case 4:
            return component.findColour (Layout::ColourIds::modulator4DarkId, true);
        case 5:
            return component.findColour (Layout::ColourIds::modulator5DarkId, true);
        case 6:
            return component.findColour (Layout::ColourIds::modulator6DarkId, true);
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            return component.findColour (Layout::ColourIds::mpeDarkId, true);
        default:
            return Colours::black;
    }
}

Path wcas::LookAndFeel::getWaveform (Wave waveType, float periods, float phase, float detail, std::function<float (float position)> distortion)
{
    if (periods <= 0.f)
        return Path();

    Path p;
    bool first = true;

    for (float x = 0.f; x <= periods; x += detail)
    {
        auto xPos = x / periods;
        auto phased = x + phase;
        auto index = (phased - std::floor (phased)) * 1000.0f;
        auto y = waves[waveType].get (index);

        if (distortion)
            y *= distortion (xPos);

        if (first)
        {
            p.startNewSubPath (xPos, y);
            first = false;
        }
        else
        {
            p.lineTo (xPos, y);
        }
    }

    return p;
}

Font wcas::LookAndFeel::getTextButtonFont (TextButton& button, int buttonHeight)
{
    return getFont (static_cast<int> (jmin (16.0f, buttonHeight * 0.6f)));
}

void wcas::LookAndFeel::drawButton (Graphics& g, wcas::Button& button)
{
    auto b = button.getPaddedBounds().toFloat();
    auto on = button.getToggleState() || button.isDown();
    auto defaultBorder = var (Array<var> { 0, 0, 0, 0 });
    auto border = getProperty (button, wcas::Button::border, defaultBorder).getArray();

    // draw background
    if ((on && button.isColourSpecified (wcas::Button::bgOnColourId)) || (!on && button.isColourSpecified (wcas::Button::bgOffColourId)))
    {
        float radius = getProperty (button, Base::cornerRadius, 0);
        g.setColour (on ? button.findColour (wcas::Button::bgOnColourId) : button.findColour (wcas::Button::bgOffColourId));

        if (radius == -1)
        {
            auto w = b.getWidth();
            auto h = b.getHeight();
            g.fillRoundedRectangle (b, (w > h) ? (h / 2) : (w / 2));
        }
        else if (radius > 0)
            g.fillRoundedRectangle (b, radius);
        else
            g.fillAll();
    }

    // draw border
    if ((on && button.isColourSpecified (wcas::Button::borderOnColourId)) || (!on && button.isColourSpecified (wcas::Button::borderOffColourId)))
    {
        g.setColour (on ? button.findColour (wcas::Button::borderOnColourId) : button.findColour (wcas::Button::borderOffColourId));
        g.fillRect (b.removeFromLeft (static_cast<int> (border->getUnchecked (0))));
        g.fillRect (b.removeFromRight (static_cast<int> (border->getUnchecked (1))));
        g.fillRect (b.removeFromTop (static_cast<int> (border->getUnchecked (2))));
        g.fillRect (b.removeFromBottom (static_cast<int> (border->getUnchecked (3))));
    }

    // draw icon
    auto icon = button.getIcon();
    Colour fill = Colours::transparentBlack;
    Colour outline = Colours::transparentBlack;

    if (button.isDown() || button.getToggleState())
    {
        if (button.isColourSpecified (Button::fillActiveColourId))
            fill = button.findColour (Button::fillActiveColourId);

        if (button.isColourSpecified (Button::outlineActiveColourId))
            outline = button.findColour (Button::outlineActiveColourId);
    }
    else
    {
        if (button.isColourSpecified (Button::fillInactiveColourId))
            fill = button.findColour (Button::fillInactiveColourId);

        if (button.isColourSpecified (Button::outlineInactiveColourId))
            outline = button.findColour (Button::outlineInactiveColourId);
    }

    int stroke = getProperty (button, wcas::Button::stroke, 2);
    auto transform = icon.getTransformToScaleToFit (button.getContentBounds().toFloat(), true, button.getIconAlign());

    g.setColour (fill);
    g.fillPath (icon, transform);

    g.setColour (outline);
    g.strokePath (icon, PathStrokeType (stroke, PathStrokeType::JointStyle::mitered, PathStrokeType::EndCapStyle::rounded), transform);
}

void wcas::LookAndFeel::drawTextfield (Graphics& g, wcas::Textfield& textfield)
{
    auto b = textfield.getLocalBounds();
    auto focused = textfield.getEditor().hasKeyboardFocus (true);
    auto bgColour = focused ? textfield.findColour (Textfield::bgFocusedColourId) : textfield.findColour (Textfield::bgRegularColourId);
    auto borderColour = focused ? textfield.findColour (Textfield::borderFocusedColourId) : textfield.findColour (Textfield::borderRegularColourId);
    auto defaultBorder = var (Array<var> { 0, 0, 0, 0 });
    auto border = getProperty (textfield, Textfield::border, defaultBorder).getArray();

    // draw background
    float radius = getProperty (textfield, Base::cornerRadius, 0);
    g.setColour (bgColour);
    if (radius > 0)
        g.fillRoundedRectangle (textfield.getLocalBounds().toFloat(), radius);
    else
        g.fillAll();

    // draw border
    g.setColour (borderColour);
    g.fillRect (b.removeFromLeft (static_cast<int> (border->getUnchecked (0))));
    g.fillRect (b.removeFromRight (static_cast<int> (border->getUnchecked (1))));
    g.fillRect (b.removeFromTop (static_cast<int> (border->getUnchecked (2))));
    g.fillRect (b.removeFromBottom (static_cast<int> (border->getUnchecked (3))));
}

void wcas::LookAndFeel::drawIndicator (Graphics& g, wcas::Indicator& indicator)
{
    auto bgColour = indicator.findColour (Indicator::backgroundColourId);
    auto lowColour = indicator.findColour (Indicator::indicatorLowColourId);
    auto highColour = indicator.findColour (Indicator::indicatorHighColourId);
    auto limitColour = indicator.findColour (Indicator::limitColourId);

    auto state = indicator.getState();
    auto ok = jmin (state, 1.0f);
    auto clip = state > 1.0f ? wcas::clamp ((state - 1.0f) * 3, 0.0f, 1.0f) : 0;
    float alpha = 1.0f - std::pow (1.0f - ok, 2);

    switch (indicator.getMode())
    {
        case Indicator::lamp:
        {
            g.setColour (bgColour);
            g.fillEllipse (indicator.getPaddedBounds().toFloat());
            g.setColour (lowColour.interpolatedWith (highColour, std::pow (state, 2)).withAlpha (alpha));
            g.fillEllipse (indicator.getPaddedBounds().toFloat());

            break;
        }
        case Indicator::meter:
        {
            // create line path
            auto b = indicator.getPaddedBounds().toFloat();
            auto step = b.getWidth() / 50.0f;
            auto dStep = static_cast<int> (std::round (2 * step));

            Path p;
            for (int x = 0; x < b.getWidth(); x += dStep)
                p.addRoundedRectangle (x, b.getY(), step, b.getHeight(), 1);

            // draw line path in bg colour
            g.setColour (bgColour);
            g.fillPath (p);

            // draw actual volume
            auto okB = b.toFloat().removeFromLeft (ok * 0.7f * b.getWidth());
            auto clipB = b.removeFromRight (0.3f * b.getWidth());

            g.saveState();
            g.reduceClipRegion (p);

            g.setColour (lowColour.interpolatedWith (highColour, std::pow (state, 4)).withAlpha (alpha));
            g.fillRect (okB);

            g.setColour (highColour);
            g.fillRect (clipB.removeFromLeft (clip * clipB.getWidth()));

            g.restoreState();

            g.setColour (limitColour);
            g.drawLine (wcas::rect::leftEdge (clipB), 2);

            break;
        }
    }
}

void wcas::LookAndFeel::drawDropTarget (Graphics& g, wcas::DropTarget& dropTarget)
{
    const auto b = dropTarget.getPaddedBounds().reduced (4);
    const auto text = dropTarget.isOver() ? dropTarget.getOverText() : dropTarget.getText();

    Path p;
    p.addRectangle (b);

    PathStrokeType stroke (1);
    auto dashes = dropTarget.getDashLengths();
    stroke.createDashedStroke (p, p, dashes.data(), dashes.size());

    g.setColour (dropTarget.findColour (Base::outlineColourId));
    g.strokePath (p, stroke);

    g.setColour (dropTarget.findColour (DropTarget::textColourId));
    g.drawText (text, b, Justification::centred);
}

CaretComponent* wcas::LookAndFeel::createCaretComponent (Component* keyFocusOwner)
{
    return new Textfield::Caret (keyFocusOwner);
}

void wcas::LookAndFeel::drawScrollbar (Graphics& g, ScrollBar& bar, int x, int y, int width, int height, bool /**/, int thumbStart, int thumbSize, bool /**/, bool /**/)
{
    g.setColour (bar.findColour (ScrollBar::backgroundColourId));
    g.fillRect (bar.getLocalBounds());
    g.setColour (bar.findColour (ScrollBar::thumbColourId));
    g.fillRect (0, thumbStart, width, thumbSize);
}

Slider::SliderLayout wcas::LookAndFeel::getSliderLayout (Slider& slider)
{
    return LookAndFeel_V2::getSliderLayout (slider);
}

Font wcas::LookAndFeel::getPopupMenuFont()
{
    return getFont (17);
}
