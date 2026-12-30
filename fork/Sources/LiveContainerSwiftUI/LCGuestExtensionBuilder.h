//
//  LCGuestExtensionBuilder.h
//  LiveContainer (fork)
//
//  Copies apps' extensions into LiveContainer during its on-device rebuild (see LCGuestExtension.h).
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface LCGuestExtensionBuilder : NSObject
/// Extension points of the app's extensions that LiveContainer can run, in display order.
+ (NSArray<NSString *> *)supportedPointsInBundle:(NSString *)bundlePath;
+ (NSString *)displayNameForPoint:(NSString *)point;
/// iOS allows one extension of this kind per app, so only one app can use it at a time.
+ (BOOL)isSingleAppPoint:(NSString *)point;
+ (NSArray<NSString *> *)allPoints;

/// apps: [{ bundlePath, folder, isShared, name, points: [extension point] }].
/// Fingerprint of what the rebuild would contain ("" when nothing).
+ (NSString *)signatureForApps:(NSArray<NSDictionary *> *)apps;
/// Fingerprint of what the running LiveContainer contains ("" when nothing).
+ (NSString *)installedSignature;
/// App folders whose extensions the running LiveContainer contains.
+ (NSSet<NSString *> *)installedFolders;
/// LiveContainer turns the executables of apps' extensions into libraries when it installs or patches an app
/// (for its helper processes). Called right before: keeps the executable aside, hidden next to it, since
/// iOS can only start the original. Does nothing for one that's already a library.
+ (void)keepOriginalOfExecutable:(NSString *)path;
/// Replaces the copied extensions in `app` (a writable copy of LiveContainer.app) with these apps'.
+ (BOOL)addExtensionsOfApps:(NSArray<NSDictionary *> *)apps toApp:(NSURL *)app error:(NSError **)error;
@end

NS_ASSUME_NONNULL_END
