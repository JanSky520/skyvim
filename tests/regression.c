#define main skyvimMain
#include "../skyvim.c"
#undef main
#undef NDEBUG
#include <assert.h>
#include "edit_checks.h"
#include "files_checks.h"
#include "render_checks.h"
#include "storage_checks.h"

static void testIndentationAccounting(void) {
    initEditor();
    editorInsertRow(0, "    <details>", 13);
    erow *row = &E.row[0];
    assert(row->firstNonblank == 4 && E.mdDetailsCandidates == 1);

    editorRowInsertChar(row, 2, "\t", 1);
    assert(row->firstNonblank == 5 && E.mdDetailsCandidates == 1);
    editorRowInsertChar(row, 0, "x", 1);
    assert(row->firstNonblank == 0 && E.mdDetailsCandidates == 0);
    editorRowDelChar(row, 0);
    assert(row->firstNonblank == 5 && E.mdDetailsCandidates == 1);
    editorRowDelChar(row, 6);
    assert(E.mdDetailsCandidates == 0);

    editorInsertRow(1, "    ", 4);
    row = &E.row[1];
    editorRowInsertChar(row, 4, "    ", 4);
    assert(row->firstNonblank == 8);
    editorRowInsertChar(row, 8, "<details>", 9);
    assert(row->firstNonblank == 8 && E.mdDetailsCandidates == 1);

    editorInsertRow(2, "中a", sizeof("中a") - 1);
    assert(editorRowPrevCx(&E.row[2], 999) == (int)sizeof("中") - 1);
    editorFreeBuffer();
}

static void testLongFilePreview(void) {
    static const char mixed[] = "header\n中文";
    size_t length = sizeof(mixed) - 1;
    assert(filesPreviewTextLength(mixed, length, 1) == length);
    assert(filesPreviewTextLength(mixed, length - 1, 1) == length - 3);
    assert(filesPreviewTextLength(mixed, length - 1, 0) == length - 1);

    char text[FILES_PREVIEW_BYTES];
    memset(text, 'x', sizeof(text));
    static const char prefix[] = "first line\nsecond long line ";
    memcpy(text, prefix, sizeof(prefix) - 1);
    length = filesPreviewTextLength(text, sizeof(text), 1);
    filesPreviewText(&files.firstPage, "sample.txt", text, length, 60, 4);
    assert(files.firstPage.count == 2);
    assert(files.firstPage.lines[1].len == 60 && !memcmp(files.firstPage.lines[1].b, "second long line ", 17));
    editorCloseFiles();
}

static void testHtmlSearchPrompt(void) {
    initEditor();
    G.terminalrows = 40;
    G.screenrows = 37;
    G.screencols = 100;
    E.filename = strdup("example.html");
    assert(E.filename != NULL && editorInitTreeSitter() == 1);
    static const char html[] = "<p>visible content</p>";
    editorInsertRow(0, html, sizeof(html) - 1);
    for (int y = 1; y < 90; y++) {
        const char *line = y == 55 ? "<p>needle</p>" : html;
        editorInsertRow(y, line, strlen(line));
    }
    editorBeginSearch();

    FILE *capture = tmpfile();
    assert(capture != NULL);
    int descriptor = fileno(capture);
    int saved = dup(STDOUT_FILENO);
    assert(saved >= 0 && dup2(descriptor, STDOUT_FILENO) >= 0);
    abuf frame = {0};
    editorRefreshHtml(&frame);
    frame.len = 0;
    assert(ftruncate(descriptor, 0) == 0 && lseek(descriptor, 0, SEEK_SET) == 0);

    const char *missing = "missing_word";
    for (const char *character = missing; *character; character++) editorSearchAppend(*character);
    editorRefreshHtml(&frame);
    assert(lseek(descriptor, 0, SEEK_SET) == 0);
    char output[8192] = {0};
    ssize_t count = read(descriptor, output, sizeof(output) - 1);
    assert(count > 0 && strstr(output, missing));
    editorProcessSearchKey(27);
    editorBeginSearch();
    for (const char *p = "needle"; *p; p++) editorSearchAppend(*p);
    frame.len = 0;
    editorRefreshHtml(&frame);
    assert(E.cy == 55 && E.htmlPreview && !E.searchChanged);
    htmlEditView view = editorHtmlEditView(E.htmlPreview, E.cy);
    assert(view.raw - E.htmlPreviewTop == G.screenrows / 2);
    editorProcessSearchKey(27);
    frame.len = 0;
    editorRefreshHtml(&frame);
    assert(!E.cy && !E.htmlPreviewTop && !E.searchLen);
    assert(dup2(saved, STDOUT_FILENO) >= 0);
    close(saved);
    fclose(capture);
    free(frame.b);
    editorFreeBuffer();
}

#if defined(__APPLE__)
static void testSharedDirectoryWatch(void) {
    char directory[] = "/tmp/skyvim-watch-test.XXXXXX";
    assert(mkdtemp(directory));
    char alias[PATH_MAX];
    assert(filesJoin(alias, directory, "."));
    fileWatchFd = kqueue();
    assert(fileWatchFd >= 0);
    assert(editorWatchAdd(directory, "first") && editorWatchAdd(alias, "second"));
    assert(fileWatchCount == 1);
    editorWatchFree();
    assert(rmdir(directory) == 0);
}
#endif

int main(void) {
    if (!setlocale(LC_CTYPE, "C.UTF-8")) assert(setlocale(LC_CTYPE, "en_US.UTF-8"));
    testIndentationAccounting();
    testLongFilePreview();
    testHtmlSearchPrompt();
    testBufferedKeys();
    testCursorWithoutHtmlPreview();
    testPasteAndUndo();
    testSearchRanges();
    testStorageChecks();
    testFilesChecks();
    testRenderChecks();
#if defined(__APPLE__)
    testSharedDirectoryWatch();
#endif
    editorFreeAllBuffers();
    puts("SkyVim regression checks passed");
    return 0;
}
