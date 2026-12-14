function imageScale(viewWidth, viewHeight, imageWidth, imageHeight, placement, centreScale) {
    if (viewWidth <= 0 || viewHeight <= 0 || imageWidth <= 0 || imageHeight <= 0) {
        return 0;
    }
    if (placement === "centre") {
        return centreScale;
    }
    if (placement === "fit") {
        return Math.min(viewWidth / imageWidth, viewHeight / imageHeight);
    }
    return Math.max(viewWidth / imageWidth, viewHeight / imageHeight);
}

function imageOffset(viewSize, imageSize, percent, placement) {
    if (placement === "fit" || placement === "centre") {
        return (viewSize - imageSize) / 2;
    }
    const focus = Math.max(0, Math.min(100, percent)) / 100;
    return Math.max(Math.min(0, viewSize - imageSize),
                    Math.min(0, viewSize / 2 - imageSize * focus));
}
