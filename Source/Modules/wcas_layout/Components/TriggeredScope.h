/*
 *  TriggeredScope.h
 *  Nylon
 *
 *  Copyright (c) 2018 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

/*
  ==============================================================================
  This file is part of the dRowAudio JUCE module
  Copyright 2004-13 by dRowAudio.
  ------------------------------------------------------------------------------
  dRowAudio is provided under the terms of The MIT License (MIT):
  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:
  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.
  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
  SOFTWARE.
  ==============================================================================
*/

namespace wcas
{

    /** Triggered Scope.
        This class is similar to the AudioOscilloscope except that it can be set to
        start on a rising or falling signal. This makes it extremely useful for very
        zoomed-in waveform viewing.
        At the expense of a large memory footpring this is also highly efficient,
        performing all its processing and image rendering on a background thread.
        This makes it suitable for use in time critical situationas such as audio
        plugins. The addSamples method simply takes a copy of the samples, everything
        else happens later.
    */
    class TriggeredScope : public Base,
                           public Timer,
                           public TimeSliceClient
    {
    public:
        enum ColourIds {
            lineColourId = 0x2020000,
            traceColourId = 0x2020001
        };

        /** The enum to use when setting the trace trigger mode. */
        enum TriggerMode {
            None = 0, //< The trace will just refresh at a constant rate.
            Up, //< The start of the trace will be a rising edge.
            Down //< The start of the trace will be a falling edge.
        };

        /** Creates a Triggered scope.
            You should really specify a backGroundThread to use and make sure you start
            it before creating the scope.
            If you pass a nullptr in here, it will create its own thread
            and manage its lifetime internally.
        */
        TriggeredScope (Base* base, TimeSliceThread* backgroundThreadToUse = nullptr)
            : Base (base),
              backgroundThreadToUse (backgroundThreadToUse, backgroundThreadToUse == nullptr),
              triggerMode (Up),
              numSamplesPerPixel (1),
              verticalZoomFactor (1.0f),
              needToUpdate (false),
              needToRepaint (true)
        {
            registerUiParameterId (zoomId);
            registerUiParameterId (samplesId);

            setNumChannels (2);

            const ScopedLock sl (imageLock);
            image = Image (Image::RGB, jmax (1, getWidth()), jmax (1, getHeight()), true);
            Graphics g (image);
            g.fillAll (Colours::transparentBlack);

            if (this->backgroundThreadToUse == nullptr)
            {
                this->backgroundThreadToUse.set (new TimeSliceThread ("Triggered Scope Rendering Thread"), true);
                this->backgroundThreadToUse->startThread (Thread::Priority::low);
            }

            this->backgroundThreadToUse->addTimeSliceClient (this);

            for (auto c : channels)
            {
                c->minBuffer.clear ((size_t) c->bufferSize);
                c->maxBuffer.clear ((size_t) c->bufferSize);
            }

            startTimerHz (30);
        }

        /** Destructor. */
        ~TriggeredScope() override
        {
            const ScopedLock sl (imageLock);

            stopTimer();

            backgroundThreadToUse->removeTimeSliceClient (this);
            if (backgroundThreadToUse.willDeleteObject())
                backgroundThreadToUse->stopThread (500);
        }

        void uiNumberParameterChanged (const String& id, const var& /**/, const var& valueDenormalized, const String& /**/) override
        {
            if (id == zoomId)
                setVerticalZoomFactor (valueDenormalized);
            else if (id == samplesId)
                setNumSamplesPerPixel (valueDenormalized);
        }

        void setNumChannels (int num)
        {
            channels.clear();

            while (channels.size() < num)
                channels.add (new Channel());

            for (auto c : channels)
            {
                c->minBuffer.clear ((size_t) c->bufferSize);
                c->maxBuffer.clear ((size_t) c->bufferSize);
            }
        }

        /** Sets the number of samples represented by each pixel on the scope.
            Setting this to a low number will give a very zoomed in display, a high
            number zoom out.
         */
        void setNumSamplesPerPixel (int newNumSamplesPerPixel)
        {
            numSamplesPerPixel.store (newNumSamplesPerPixel);
        }

        /** Sets the vertical zoom factor of the display. */
        void setVerticalZoomFactor (float newVerticalZoomFactor)
        {
            verticalZoomFactor.store (newVerticalZoomFactor);
        }

        /** Sets the vertical zoom offset of the display. */
        void setVerticalZoomOffset (float newVerticalZoomOffset, int ch)
        {
            if (verticalZoomOffset.size() < ch + 1)
                verticalZoomOffset.resize (ch + 1);

            verticalZoomOffset.set (ch, newVerticalZoomOffset);
        }

        /** Sets the type of change that will trigger a trace. */
        void setTriggerMode (TriggerMode newTriggerMode)
        {
            if (newTriggerMode == None || newTriggerMode == Up || newTriggerMode == Down)
                triggerMode = newTriggerMode;
        }

        /** Set channel to trigger on, -1 ave of all channels */
        void setTriggerChannel (int ch)
        {
            triggerChannel = ch;
        }

        /** Set level to trigger on */
        void setTriggerLevel (float l)
        {
            triggerLevel = l;
        }

        void setTriggerPos (float l)
        {
            triggerPos = l;
        }

        void setDrawTriggerPos (bool d)
        {
            drawTriggerPos = d;
        }

        /** Adds a block of samples to the scope.
            Simply call this from your audio callback or similar to render the scope.
            This is a very quick method as it only takes a copy of the samples. All the
            processing and image rendering is performed on a backgroudn thread.
        */
        void addSamples (const float* samples, int numSamples)
        {
            const float* const data[] = { samples };

            AudioBuffer<float> buffer ((float* const*) data, 1, numSamples);
            addSamples (buffer);
        }

        void addSamples (const AudioBuffer<float>& buffer)
        {
            jassert (buffer.getNumChannels() == channels.size());

            for (int i = 0; i < jmin (buffer.getNumChannels(), channels.size()); i++)
            {
                const float* samples = buffer.getReadPointer (i);
                const int numSamples = buffer.getNumSamples();

                // if we don't have enough space in the fifo, clear out some old samples
                const int numFreeInBuffer = channels[i]->samplesToProcess.getNumFree();
                if (numFreeInBuffer < numSamples)
                    channels[i]->samplesToProcess.removeSamples (numFreeInBuffer);

                channels[i]->samplesToProcess.writeSamples (samples, numSamples);
            }

            needToUpdate = true;
        }

        /** @internal */
        void resized() override
        {
            const ScopedLock sl (imageLock);

            image = Image (Image::ARGB, jmax (1, getWidth()), jmax (1, getHeight()), true);
            Graphics g (image);
            g.fillAll (findColour (Base::backgroundColourId));

            needToRepaint = true;
        }

        /** @internal */
        void paint (Graphics& g) override
        {
            const ScopedLock sl (imageLock);

            g.drawImageAt (image, 0, 0);

            g.setColour (findColour (lineColourId).withMultipliedAlpha (0.5f));
            if (triggerMode != None && drawTriggerPos)
            {
                const int w = image.getWidth();
                const int h = image.getHeight();
                int ch = jmax (0, triggerChannel);
                const float y = (1.0f - (0.5f + (0.5f * verticalZoomFactor * (verticalZoomOffset[ch] + triggerLevel)))) * h;

                g.drawHorizontalLine (roundToInt (y), 0.0f, w);
                g.drawVerticalLine (roundToInt (w * triggerPos), 0.0f, h);
            }
        }

        /** @internal */
        void timerCallback() override
        {
            if (needToRepaint)
                repaint();
        }

        /** @internal */
        int useTimeSlice() override
        {
            if (needToUpdate)
            {
                processPendingSamples();
                renderImage();

                needToUpdate = false;
            }

            return 10;
        }

    public:
        const String zoomId = "/oscilloscope/zoom";
        const String samplesId = "/oscilloscope/samples";

    private:
        struct Channel
        {
            Channel() : numLeftToAverage (4),
                        bufferSize (4096),
                        bufferWritePos (0),
                        minBuffer ((size_t) bufferSize),
                        maxBuffer ((size_t) bufferSize),
                        currentMax (-1.0f),
                        currentMin (1.0f),
                        samplesToProcess (32768),
                        tempProcessingBlock (32768) {}

            int numLeftToAverage;
            int bufferSize, bufferWritePos;
            HeapBlock<float> minBuffer, maxBuffer;
            float currentMax, currentMin;
            FifoBuffer<float> samplesToProcess;
            HeapBlock<float> tempProcessingBlock;
        };

        void processPendingSamples()
        {
            for (auto c : channels)
            {
                int numSamples = c->samplesToProcess.getNumAvailable();
                c->samplesToProcess.readSamples (c->tempProcessingBlock, numSamples);
                float* samples = c->tempProcessingBlock.getData();

                while (--numSamples >= 0)
                {
                    const float currentSample = *samples++;

                    if (currentSample < c->currentMin)
                        c->currentMin = currentSample;
                    if (currentSample > c->currentMax)
                        c->currentMax = currentSample;

                    if (--c->numLeftToAverage == 0)
                    {
                        c->minBuffer[c->bufferWritePos] = c->currentMin;
                        c->maxBuffer[c->bufferWritePos] = c->currentMax;

                        c->currentMax = -1.0f;
                        c->currentMin = 1.0f;

                        ++c->bufferWritePos %= c->bufferSize;
                        c->numLeftToAverage = numSamplesPerPixel;
                    }
                }
            }
        }

        void renderImage()
        {
            const ScopedLock sl (imageLock);

            image.clear ({ 0, 0, image.getWidth(), image.getHeight() }, Colours::transparentBlack);
            Graphics g (image);
            g.fillAll (Colours::transparentBlack);

            const int w = image.getWidth();
            const int h = image.getHeight();

            int bufferReadPos = getTriggerPos();
            bufferReadPos -= roundToInt (w * triggerPos);
            if (bufferReadPos < 0)
                bufferReadPos += channels[0]->bufferSize;

            int ch = 0;
            for (auto c : channels)
            {
                g.setColour (findColour (traceColourId));

                Path p;
                int pos = bufferReadPos;
                int currentX = 0;
                while (currentX < w)
                {
                    ++pos;
                    if (pos == c->bufferSize)
                        pos = 0;

                    const float top = (1.0f - (0.5f + (0.5f * verticalZoomFactor * (verticalZoomOffset[ch] + c->maxBuffer[pos])))) * h;
                    const float bottom = (1.0f - (0.5f + (0.5f * verticalZoomFactor * (verticalZoomOffset[ch] + c->minBuffer[pos])))) * h;
                    const auto av = (top + bottom) / 2.0f;

                    if (currentX == 0)
                        p.startNewSubPath (0, av);
                    else
                        p.lineTo (currentX, av);

                    ++currentX;
                }

                g.strokePath (p, PathStrokeType (1));
                ch++;
            }

            needToRepaint = true;
        }

        int getTriggerPos()
        {
            const int w = image.getWidth();
            int bufferReadPos = 0;
            auto minBuffer = [&] (int i) -> float {
                if (triggerChannel == -1)
                {
                    float sum = 0;
                    for (auto c : channels)
                        sum += c->minBuffer[i];

                    return sum / channels.size();
                }
                else
                    return channels[triggerChannel]->minBuffer[i];
            };

            auto maxBuffer = [&] (int i) -> float {
                if (triggerChannel == -1)
                {
                    float sum = 0;
                    for (auto c : channels)
                        sum += c->maxBuffer[i];

                    return sum / channels.size();
                }
                else
                    return channels[triggerChannel]->maxBuffer[i];
            };

            if (auto* c = triggerChannel >= 0 ? channels[triggerChannel] : channels.getFirst())
            {
                bufferReadPos = c->bufferWritePos - w;
                if (bufferReadPos < 0)
                    bufferReadPos += c->bufferSize;

                if (triggerMode != None)
                {
                    int posToTest = bufferReadPos;
                    int numToSearch = c->bufferSize;

                    while (--numToSearch >= 0)
                    {
                        int prevPosToTest = posToTest - 1;
                        if (prevPosToTest < 0)
                            prevPosToTest += c->bufferSize;

                        if (triggerMode == Up)
                        {
                            if (minBuffer (prevPosToTest) <= triggerLevel && maxBuffer (posToTest) > triggerLevel)
                            {
                                bufferReadPos = posToTest;
                                break;
                            }
                        }
                        else
                        {
                            if (minBuffer (prevPosToTest) > triggerLevel && maxBuffer (posToTest) <= triggerLevel)
                            {
                                bufferReadPos = posToTest;
                                break;
                            }
                        }

                        if (--posToTest < 0)
                            posToTest += c->bufferSize;
                    }
                }
            }

            return bufferReadPos;
        }

    private:
        OptionalScopedPointer<TimeSliceThread> backgroundThreadToUse;
        TriggerMode triggerMode;
        std::atomic<int> numSamplesPerPixel;
        std::atomic<float> verticalZoomFactor;
        Array<float> verticalZoomOffset;
        float triggerLevel = 0.0f;
        float triggerPos = 0.0f;
        int triggerChannel = -1;
        bool drawTriggerPos = false;
        OwnedArray<Channel> channels;
        bool needToUpdate;
        bool needToRepaint;
        Image image;
        CriticalSection imageLock;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TriggeredScope)
    };
}
