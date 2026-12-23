#import <Cocoa/Cocoa.h>

/* MiniFB rend le fond de la fenêtre transparent : on remet le fond normal. */
void setOpaqueTitleBar(void) {
	for (NSWindow *w in [NSApp windows]) {
		[w setBackgroundColor:[NSColor windowBackgroundColor]];
	}
}