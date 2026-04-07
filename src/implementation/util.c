#include "../../src/core.h"
#include "raylib.h"

void mapRectToViewPort(Rectangle viewPort, Rectangle inRect,
                       Rectangle *outRect) {
  outRect->x = inRect.x - viewPort.x;
  outRect->y = inRect.y - viewPort.y;
  outRect->height = inRect.height;
  outRect->width = inRect.width;
}

bool isRectInViewPort(Rectangle viewPort, Rectangle rect) {
  if (viewPort.x > rect.x + rect.width) {
    return false;
  }

  if (viewPort.y > rect.y + rect.height) {
    return false;
  }

  if (viewPort.x + viewPort.width < rect.x) {
    return false;
  }

  if (viewPort.y + viewPort.height < rect.y) {
    return false;
  }

  return true;
}