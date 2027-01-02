// swift-tools-version: 5.9
import PackageDescription

// SwiftTerm by Miguel de Icaza and contributors (MIT), release 1.15.0.
let package = Package(
    name: "Session",
    platforms: [.macOS(.v13)],
    dependencies: [
        .package(url: "https://github.com/migueldeicaza/SwiftTerm.git", revision: "dd2fb8ac5b861e7bf617c872895e338f38165648")
    ],
    targets: [
        .executableTarget(name: "Session", dependencies: [.product(name: "SwiftTerm", package: "SwiftTerm")])
    ]
)
