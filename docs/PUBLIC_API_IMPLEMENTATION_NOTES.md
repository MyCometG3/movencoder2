# Public/Internal API Separation - Implementation Notes

**Last Updated:** December 2026

**Summary:** This document records the completed public/internal API separation and framework target configuration.

**Status:** ✅ **COMPLETE** - All components implemented including framework target configuration

---

## What Was Implemented

### 1. Directory Structure ✅

Created `movencoder2/Public/` directory containing public API headers:

```
movencoder2/Public/
├── MovEncoder2.h            # Umbrella header (3.1 KB)
├── METranscoder.h           # Main transcoding controller (4.8 KB)
├── MEVideoEncoderConfig.h   # Type-safe configuration (1.7 KB)
└── METypes.h                # Public enums (693 bytes)
```

### 2. Umbrella Header ✅

**File:** `movencoder2/Public/MovEncoder2.h`

- Comprehensive documentation with usage examples
- Imports all public headers
- Declares public progress callback constants
- Designed for `#import <MovEncoder2/MovEncoder2.h>` usage

### 3. Internal API Markers ✅

Added `@internal` documentation warnings to **22 internal headers**:

**Core Layer:**
- `MEManager.h` - Video encoding pipeline manager
- `MEAudioConverter.h` - Audio processing coordinator
- `MEManager+Internal.h` - Internal MEManager category interfaces
- `METranscoder+Internal.h` - Internal METranscoder interfaces
- `MEAudioConverter+Internal.h` - Internal MEAudioConverter interfaces

**Pipeline Layer:**
- `MEEncoderPipeline.h` - Video encoder abstraction
- `MEFilterPipeline.h` - Video filter graph management
- `MESampleBufferFactory.h` - Sample buffer creation

**IO Layer:**
- `MEInput.h` - Asset reading abstraction
- `MEOutput.h` - Asset writing abstraction
- `SBChannel.h` - Sample buffer channel coordination

**Utils Layer:**
- `MECommon.h` - Common definitions and utilities
- `MEUtils.h` - Video format utilities (implementation split into helpers)
- `MEPixelFormatUtils.h` - Pixel format helpers (internal)
- `MEMetadataExtractor.h` - Metadata extraction helpers (internal)
- `MESecureLogging.h` - Secure logging infrastructure
- `MEProgressUtil.h` - Progress calculation utilities
- `MEErrorFormatter.h` - Error message formatting
- `MECodecUtils.h` - Codec format utilities
- `MEH26xNALUtils.h` - H.264/H.265 NAL utilities
- `parseUtil.h` - Parameter parsing utilities
- `monitorUtil.h` - Signal monitoring utilities

### 4. Documentation Suite ✅

Created comprehensive documentation (60+ KB total):

#### User Documentation

**API_GUIDELINES.md** (9 KB)
- Complete public API reference
- Usage patterns and best practices
- Configuration key reference
- API stability guarantees
- Future framework/package manager integration plans

**USAGE_EXAMPLES.md** (15 KB)
- Quick start guide
- Video encoding examples (H.264, H.265, AVFoundation, libavcodec)
- Audio encoding examples (AAC, bit depth conversion, channel layouts)
- Progress monitoring patterns
- Error handling examples
- Cancellation examples
- Time range selection
- Command-line tool integration example
- Batch processing patterns
- Troubleshooting guide

**MIGRATION_GUIDE.md** (14 KB)
- Migration from internal APIs
- Common migration patterns
- Before/after code examples
- Incremental migration strategy
- Testing recommendations
- Common issues and solutions

#### Setup Documentation

**XCODE_PROJECT_SETUP.md** (7 KB)
- Step-by-step Xcode configuration instructions
- How to mark headers as public
- Framework structure verification
- Module map configuration
- Build settings configuration
- Future SwiftPM/CocoaPods setup examples
- Validation checklist

#### Maintainer Documentation

**INTERNAL_API_REFERENCE.md** (14 KB)
- Complete internal architecture reference
- Component responsibilities
- Data flow diagrams
- Threading model
- Extension points
- Testing guidelines
- Performance considerations
- Debugging tips

#### Updated Files

**README.md**
- Updated "Source Tree Layout" section
- Added public/internal API distinction with icons (🔓 public, 🔒 internal)
- Added reference to API_GUIDELINES.md

---

### 5. Framework Target Configuration ✅

**Completed:** MovEncoder2Framework target has been successfully implemented and configured.

#### Implemented Components:

1. **Framework Target Created**
   - Target: MovEncoder2Framework
   - Product: MovEncoder2.framework
   - Architecture: arm64
   - Deployment Target: macOS 15.0

2. **Public Headers Configured**
   - All 4 public headers properly marked as "Public"
   - Headers accessible via `#import <MovEncoder2/MovEncoder2.h>`
   - Internal headers remain private

3. **Build Settings Configured**
   - Public Headers Folder Path: `$(CONTENTS_FOLDER_PATH)/Headers`
   - Module support enabled (DEFINES_MODULE = YES)
   - Proper header search paths configured

4. **Framework Verified**
   - ✅ Framework builds successfully
   - ✅ Only public headers in framework's Headers/ directory
   - ✅ Module map auto-generated
   - ✅ Standard framework structure verified

5. **Schemes Configured**
   - All schemes (movencoder2, MovEncoder2Framework, movencoder2Tests)
   - Configured as shared schemes for team development
   - No duplicate schemes

**See `docs/FRAMEWORK_TARGET_SETUP.md` for complete framework target documentation.**

---

## Optional Future Enhancements

The following enhancements could be added in the future:

---

## Architecture Overview

### Public API Surface

The public API provides a high-level interface focused on transcoding operations:

```
┌─────────────────────────────────────────┐
│         Public API Layer                 │
│                                          │
│  • METranscoder                          │
│    - Main transcoding controller         │
│    - Progress callbacks                  │
│    - Configuration management            │
│                                          │
│  • MEVideoEncoderConfig                  │
│    - Type-safe encoder configuration     │
│                                          │
│  • METypes                               │
│    - MEVideoCodecKind enum               │
│                                          │
│  • Progress Constants                    │
│    - kProgressPercentKey, etc.           │
└─────────────────────────────────────────┘
           ▲ Uses (via umbrella header)
           │
    Application Code
```

### Internal Implementation

Internal APIs handle the complexity of media processing:

```
┌─────────────────────────────────────────┐
│      Internal Implementation             │
│                                          │
│  Core/    - MEManager, MEAudioConverter  │
│  Pipeline/ - Encoders, Filters, Buffers  │
│  IO/       - Input/Output, Channels      │
│  Utils/    - Logging, Parsing, Progress  │
│  Config/   - Internal config helpers     │
│                                          │
└─────────────────────────────────────────┘
```

This separation provides:
- **Stability** for users (public API changes rarely)
- **Flexibility** for maintainers (internal refactoring is safe)
- **Clarity** about what's supported vs. implementation details

---

## Benefits of This Implementation

### For Library Users

✅ **Clear API surface** - Only 4 headers to understand  
✅ **Stable interface** - Breaking changes avoided  
✅ **Great documentation** - Examples for every use case  
✅ **Framework ready** - Can be distributed as .framework  
✅ **Future-proof** - Ready for package managers  

### For Library Maintainers

✅ **Internal flexibility** - Refactor without breaking users  
✅ **Clear boundaries** - Public vs. internal separation  
✅ **Better testing** - Test public API contracts  
✅ **Easier support** - Users only use documented APIs  
✅ **Maintainer docs** - Internal architecture documented  

### For the Project

✅ **Professional** - Matches industry standards  
✅ **Distributable** - Ready for SwiftPM/CocoaPods  
✅ **Maintainable** - Clear structure and documentation  
✅ **Approachable** - Easy for new users to adopt  

---

### Swift Package Manager Support

Create `Package.swift`:

```swift
// swift-tools-version:5.5
import PackageDescription

let package = Package(
    name: "MovEncoder2",
    platforms: [.macOS(.v12)],
    products: [
        .library(name: "MovEncoder2", targets: ["MovEncoder2"])
    ],
    targets: [
        .target(
            name: "MovEncoder2",
            path: "movencoder2",
            publicHeadersPath: "Public"
        )
    ]
)
```

### CocoaPods Support

Create `MovEncoder2.podspec`:

```ruby
Pod::Spec.new do |s|
  s.name         = "MovEncoder2"
  s.version      = "1.16"
  s.summary      = "QuickTime movie transcoding library"
  s.homepage     = "https://github.com/MyCometG3/movencoder2"
  s.license      = { :type => "GPL-2.0-or-later", :file => "COPYING.txt" }
  s.author       = "MyCometG3"
  s.platform     = :osx, "15.0"
  s.source       = { :git => "https://github.com/MyCometG3/movencoder2.git", :tag => "#{s.version}" }
  s.source_files = "movencoder2/**/*.{h,m}"
  s.public_header_files = "movencoder2/Public/*.h"
  s.frameworks   = "Foundation", "AVFoundation", "CoreMedia"
end
```

### Semantic Versioning

With stable public API, adopt semantic versioning:
- **Major** (X.0.0) - Breaking public API changes
- **Minor** (1.X.0) - New features, backward compatible
- **Patch** (1.0.X) - Bug fixes, backward compatible

---

## Testing Recommendations

### After Xcode Configuration

1. **Build Test**
   ```bash
   xcodebuild -project movencoder2.xcodeproj -scheme movencoder2 build
   ```

2. **Framework Structure Test**
   ```bash
   # Verify only public headers are in framework
   ls -R MovEncoder2.framework/Versions/A/Headers/
   # Should only show: MovEncoder2.h, METranscoder.h, MEVideoEncoderConfig.h, METypes.h
   ```

3. **Import Test**
   ```objective-c
   #import <MovEncoder2/MovEncoder2.h>
   
   int main() {
       METranscoder *t = [[METranscoder alloc] initWithInput:nil output:nil];
       return 0;
   }
   ```

4. **Functionality Test**
   - Run existing test suite
   - Verify all tests still pass
   - Add tests for public API usage patterns

---

## Files Changed Summary

### Implementation inventory

The following files comprise the public API and documentation implementation:
- `movencoder2/Public/MovEncoder2.h` (umbrella header)
- `movencoder2/Public/METranscoder.h` (copy)
- `movencoder2/Public/MEVideoEncoderConfig.h` (copy)
- `movencoder2/Public/METypes.h` (copy)
- `docs/API_GUIDELINES.md`
- `docs/USAGE_EXAMPLES.md`
- `docs/MIGRATION_GUIDE.md`
- `docs/XCODE_PROJECT_SETUP.md`
- `docs/INTERNAL_API_REFERENCE.md`

### Modified Files (23 files)
- `README.md` (updated API structure section)
- 22 internal headers (added `@internal` markers)

### Total Changes
- **+65 KB** of documentation
- **9 files** created
- **23 files** modified (minimal changes - added doc comments)
- **Zero breaking changes** to existing code

---

## Validation Checklist

Before merging, verify:

- [x] All documentation files are present and complete
- [x] Public/ directory contains 4 headers
- [x] All 22 internal headers have `@internal` markers
- [x] README reflects new structure
- [ ] No changes to actual implementation code (except doc comments)
- [x] Xcode project configured
- [x] Framework builds successfully
- [x] Public headers accessible via umbrella header
- [x] Internal headers not visible in framework

---

## Questions or Issues?

This implementation follows industry best practices for Objective-C framework development:
- Apple's Framework Programming Guide
- CocoaPods/Carthage patterns
- Swift Package Manager conventions

If you have questions about:
- **The public API choices** → See `docs/API_GUIDELINES.md`
- **Xcode configuration** → See `docs/XCODE_PROJECT_SETUP.md`
- **Migration concerns** → See `docs/MIGRATION_GUIDE.md`
- **Internal architecture** → See `docs/INTERNAL_API_REFERENCE.md`

---

## Acknowledgments

This work implements the vision outlined in the README:
> "Extract clear Public API surface (METranscoder, MEVideoEncoderConfig, selective progress callbacks)"
> "Add umbrella header (MovEncoder2.h)"
> "Optionally prepare for SwiftPM / CocoaPods distribution"

The foundation is now in place. The remaining Xcode project configuration is straightforward and documented in detail.

---

**Reference:** `docs/XCODE_PROJECT_SETUP.md` documents the completed Xcode project configuration and serves as a maintenance reference.
