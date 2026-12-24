// Draws the app icon around the emblem from the game's intro. Usage: swift make-icon.swift emblem.png size out.png
import AppKit
let a = CommandLine.arguments, n = Int(a[2])!, s = CGFloat(n) / 1024
let pic = NSBitmapImageRep(data: try! Data(contentsOf: URL(fileURLWithPath: a[1])))!
let c = NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: n, pixelsHigh: n, bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true,
                         isPlanar: false, colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0)!
NSGraphicsContext.current = NSGraphicsContext(bitmapImageRep: c)
NSGraphicsContext.current!.imageInterpolation = .high
let m: CGFloat = n < 64 ? 0 : 100                     // small icons use the whole square
let box = NSRect(x: m * s, y: m * s, width: (1024 - 2 * m) * s, height: (1024 - 2 * m) * s)
let r = box.width * 0.225
NSColor.black.set(); NSBezierPath(roundedRect: box, xRadius: r, yRadius: r).fill()
let w = box.width * 0.93, h = w * CGFloat(pic.pixelsHigh) / CGFloat(pic.pixelsWide)
pic.draw(in: NSRect(x: box.midX - w / 2, y: box.midY - h / 2, width: w, height: h), from: .zero, operation: .sourceOver, fraction: 1,
         respectFlipped: false, hints: [.interpolation: NSImageInterpolation.high.rawValue])
if n >= 64 { NSColor(red: 0.93, green: 0.78, blue: 0.30, alpha: 1).set()
  let p = NSBezierPath(roundedRect: box.insetBy(dx: 9 * s, dy: 9 * s), xRadius: r - 9 * s, yRadius: r - 9 * s); p.lineWidth = 18 * s; p.stroke() }
try! c.representation(using: .png, properties: [:])!.write(to: URL(fileURLWithPath: a[3]))
