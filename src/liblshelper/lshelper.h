#pragma once

#include <effect/effectwindow.h>

#include <QSet>
#include <QStringList>

#include <functional>

namespace KWin
{

// Corner shape settings and window bookkeeping shared by the
// LightlyShaders effect and the LightlyShaders blur effect.
class LSHelper
{
public:
    // Reloads the settings and re-decides which windows are managed
    void reconfigure();

    // Decides whether the window is managed, depending on its type and class
    void reevaluate(EffectWindow *w);
    // Decides it again whenever the window's class, caption or decoration changes, which some
    // applications only set after the window is shown, or when it is tiled, then calls changed
    // if there is one. Disconnected with context.
    void watch(EffectWindow *w, QObject *context, const std::function<void(EffectWindow *)> &changed = {});
    void windowDeleted(EffectWindow *w);

    // Whether the corners should be drawn in the window's current state
    // (not fullscreen, not skipped while maximized or tiled)
    bool shouldRound(EffectWindow *w) const;
    // Whether the window is big enough to have rounded corners. Tiny helper windows
    // would otherwise be drawn as a small circle or outline.
    bool cornersFit(EffectWindow *w) const;

    int roundness() const
    {
        return m_size;
    }
    int shadowOffset() const
    {
        return m_shadowOffset;
    }
    bool isSquircle() const
    {
        return m_squircle;
    }
    int squircleRatio() const
    {
        return m_squircleRatio;
    }

private:
    bool isManagedWindow(EffectWindow *w) const;

    int m_size = 0;
    bool m_squircle = false;
    int m_squircleRatio = 0;
    int m_shadowOffset = 0;
    bool m_disabledForMaximized = false;
    bool m_disabledForTiled = false;
    QStringList m_excludedClasses;

    QSet<EffectWindow *> m_managed;
};

} // namespace KWin
