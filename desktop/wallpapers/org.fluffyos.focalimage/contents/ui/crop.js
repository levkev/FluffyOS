function coverScale(viewWidth, viewHeight, imageWidth, imageHeight) {
    if (imageWidth <= 0 || imageHeight <= 0) {
        return 0;
    }
    return Math.max(viewWidth / imageWidth, viewHeight / imageHeight);
}

function focalOffset(viewSize, imageSize, percent) {
    const focus = Math.max(0, Math.min(100, percent)) / 100;
    return Math.max(Math.min(0, viewSize - imageSize),
                    Math.min(0, viewSize / 2 - imageSize * focus));
}
