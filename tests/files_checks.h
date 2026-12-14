static void testFilesDetails(const char *path) {
    char mode[17], date[20], size[32];
    filesFormatMode(mode, S_IFREG | 04750, 1);
    assert(!strcmp(mode, "-rwsr-x---  4750"));
    filesFormatMode(mode, S_IFDIR | 03644, 0);
    assert(!strcmp(mode, "drw-r-Sr-T"));
    filesFormatMode(mode, S_IFLNK | 0777, 0);
    assert(!strcmp(mode, "lrwxrwxrwx"));
    editorFormatFileSize(size, sizeof(size), 1536);
    assert(!strcmp(size, "1.50 KiB"));

    /* Selection metadata is independent of the delayed content preview. */
    char selected[PATH_MAX];
    assert(files.previewAt && filesTrackSelection(selected) && !files.previewEntry.error);
    struct stat info;
    assert(lstat(path, &info) == 0 && filesSameIdentity(&files.previewEntry.info, &info));
    filesFormatTime(date, info.st_mtime, 19);
    assert(strlen(date) == 19);
    int hasCreated = files.hasCreated;
    files.hasCreated = 0;
    abuf out = {0};
    for (int width = 38; width <= 136; width++) {
        filesLayout view = {.x=1, .y=1, .width=width, .height=12};
        out.len = 0;
        assert(!filesDrawFooter(&out, view));
        abAppend(&out, "", 1);
        assert(strstr(out.b, "1 B") && (strstr(out.b, "-rw-------") || strstr(out.b, "0600")));
        assert(strstr(out.b, "N/A") && !strstr(out.b, "Created") && !strstr(out.b, "Modified"));
        assert(!strstr(out.b, "Size") && !strstr(out.b, "Mode") && !strstr(out.b, "Permissions"));
        if (NERD_FILE_ICONS) {
            assert(strstr(out.b, "\uF0A0") && strstr(out.b, "\uF023"));
            assert(strstr(out.b, "\uF271") && strstr(out.b, "\uF017"));
        }
        for (const char *p = out.b; (p = strstr(p, "\x1b[")); p += 2) {
            int row, col;
            char command;
            if (sscanf(p, "\x1b[%d;%d%c", &row, &col, &command) == 3 && command == 'H')
                assert(row == view.y + view.height - 2 && col > view.x && col < view.x + width - 1);
        }
        assert(!strstr(out.b, "Space Mark") && !strstr(out.b, "Esc"));
        if (width >= 86) assert(strstr(out.b, date) && strstr(out.b, "0600"));
    }
    files.hasCreated = hasCreated;
    if (hasCreated) {
        filesFormatTime(date, files.created, 19);
        out.len = 0;
        filesDrawDetails(&out, 2, 2, 100);
        abAppend(&out, "", 1);
        assert(strstr(out.b, date));
    }
    free(out.b);

    assert(chmod(path, 0640) == 0);
    files.refreshAt = 0;
    filesCheckForChanges();
    assert(!files.previewTracked && filesTrackSelection(selected));
    assert((files.previewEntry.info.st_mode & 0777) == 0640);
}

static void assertFilesPreviewRow(int index, const char *text) {
    const abuf *line=filesPreviewRow(index,0);
    assert(line);
    size_t n=strlen(text);
    for (size_t i=0;i+n<=line->len;i++) if (!memcmp(line->b+i,text,n)) return;
    assert(0 && "missing preview text");
}

static void testFilesPreviewScroll(void) {
    char directory[]="/tmp/skyvim-preview.XXXXXX";
    assert(mkdtemp(directory));
    char path[PATH_MAX], folder[PATH_MAX], child[PATH_MAX];
    assert(filesJoin(path,directory,"lines.txt") && filesJoin(folder,directory,"sub"));
    assert(mkdir(folder,0700)==0);
    for (int i=0;i<20;i++) {
        char name[16];
        snprintf(name,sizeof(name),"item%02d",i);
        assert(filesJoin(child,folder,name));
        int fd=open(child,O_CREAT|O_EXCL|O_WRONLY,0600);
        assert(fd>=0 && close(fd)==0);
    }
    FILE *out=fopen(path,"w");
    assert(out);
    for (int i=0;i<1800;i++)
        assert(fprintf(out,"row%04d 中文%070d\r\n",i,i)>0);
    assert(fclose(out)==0);
    G.terminalrows=24;
    G.screencols=100;
    filesLayout view=filesWindow();
    assert(filesChangeDirectory(directory,"lines.txt")==0);
    size_t selected=files.selected;
    filesBuildPreview(view.preview-2,view.rows);
    G.mousex=filesPreviewColumn(view)+1;
    G.mousey=view.y+2;
    editorFilesKey(MOUSE_DOWN);
    G.mousey++;
    editorFilesKey(MOUSE_CLICK);
    editorFilesKey(MOUSE_UP);
    assertFilesPreviewRow(0,"row0000 中文");
    /* Scroll across sample and UTF-8 boundaries, then back into evicted pages. */
    for (int i=1;i<=1800;i++) {
        editorFilesKey(MOUSE_DOWN);
        int top=i<1800-view.rows?i:1800-view.rows;
        char expected[16];
        snprintf(expected,sizeof(expected),"row%04d",top);
        assertFilesPreviewRow(0,expected);
        snprintf(expected,sizeof(expected),"row%04d",top+view.rows-1);
        assertFilesPreviewRow(view.rows-1,expected);
    }
    assert(files.selected==selected && files.currentTop==0 && !files.firstPage.lines);
    for (int i=0;i<1800;i++) editorFilesKey(MOUSE_UP);
    assertFilesPreviewRow(0,"row0000 中文");
    assert(files.topPage==&files.firstPage && !files.previewTop);
    editorFilesKey(MOUSE_DOWN);
    assertFilesPreviewRow(0,"row0001");
    G.mousex=filesCurrentColumn(view);
    editorFilesKey(MOUSE_UP);
    assert(files.selected==0 && !files.previewTop && files.previewAt);
    G.mousex=filesPreviewColumn(view);
    editorFilesKey(MOUSE_DOWN);
    assertFilesPreviewRow(0,"item01");
    for (int i=0;i<20;i++) editorFilesKey(MOUSE_DOWN);
    assertFilesPreviewRow(view.rows-1,"item19");
    editorFilesKey('s');
    assert(!files.previewTop && !files.firstPage.lines);
    editorCloseFiles();
    for (int i=0;i<20;i++) {
        char name[16];
        snprintf(name,sizeof(name),"item%02d",i);
        assert(filesJoin(child,folder,name) && unlink(child)==0);
    }
    assert(unlink(path)==0 && rmdir(folder)==0 && rmdir(directory)==0);
}

static void testFilesChecks(void) {
    testFilesPreviewScroll();
    char directory[] = "/tmp/skyvim-files-test.XXXXXX";
    assert(mkdtemp(directory));
    char path[PATH_MAX], replacement[PATH_MAX], linkPath[PATH_MAX], subdir[PATH_MAX];
    assert(filesJoin(path, directory, "alpha.txt"));
    assert(filesJoin(replacement, directory, ".replacement"));
    assert(filesJoin(linkPath, directory, "Link"));
    assert(filesJoin(subdir, directory, "z-dir"));
    assert(mkdir(subdir, 0700) == 0);
    assert(symlink("alpha.txt", linkPath) == 0);
    int fd = open(path, O_CREAT | O_EXCL | O_WRONLY, 0600);
    assert(fd >= 0 && write(fd, "a", 1) == 1 && close(fd) == 0);
    fd = open(replacement, O_CREAT | O_EXCL | O_WRONLY, 0600);
    assert(fd >= 0 && write(fd, "b", 1) == 1 && close(fd) == 0);

    for (int hidden = 0; hidden <= 1; hidden++) {
        files.hidden = hidden;
        filesList all = {0};
        assert(filesReadList(directory, &all, 0) == 0);
        assert(all.count == (size_t)(3 + hidden) && all.entries[0].directory);
        for (size_t rows = 1; rows <= all.count + 1; rows++) {
            filesList preview = {0};
            assert(filesReadList(directory, &preview, rows) == 0);
            assert(preview.total == all.count);
            assert(preview.count == (rows < all.count ? rows : all.count));
            for (size_t i = 0; i < preview.count; i++)
                assert(filesCompare(&preview.entries[i], &all.entries[i]) == 0);
            filesFreeList(&preview);
        }
        filesFreeList(&all);
    }

    /* An external replacement between display and keypress must survive. */
    files.hidden = 0;
    assert(filesChangeDirectory(directory, "z-dir") == 0);
    filesBuildPreview(40, 5);
    assert(!strcmp(files.contents, "0"));
    assert(filesChangeDirectory(directory, "alpha.txt") == 0);
    testFilesDetails(path);
    filesBuildPreview(40, 5);
    assert(rename(replacement, path) == 0);
    filesStartPrompt(FILES_RENAME);
    assert(files.prompt == FILES_BROWSE);
    filesToggleMark();
    assert(!files.current.marked);
    filesDeleteSelection();
    assert(!filesHistory && access(path, F_OK) == 0);

    /* The link has a different identity from its previewed target. */
    filesSelect(filesFind(&files.current, "Link", SIZE_MAX));
    filesBuildPreview(40, 5);
    assert(S_ISLNK(files.previewEntry.info.st_mode) && S_ISREG(files.previewStamp.info.st_mode));
    filesDeleteSelection();
    assert(filesHistory && access(linkPath, F_OK) < 0 && access(path, F_OK) == 0);
    filesUndoLast();
    struct stat info;
    assert(!filesHistory && lstat(linkPath, &info) == 0 && S_ISLNK(info.st_mode));

    /* Reclassify a symlink when its target changes in another directory. */
    assert(unlink(linkPath) == 0 && symlink("z-dir/target", linkPath) == 0);
    char target[PATH_MAX];
    assert(filesJoin(target, subdir, "target"));
    assert(filesChangeDirectory(directory, "Link") == 0);
    filesBuildPreview(40, 5);
    assert(!files.current.entries[files.selected].directory);
    assert(mkdir(target, 0700) == 0);
    files.refreshAt = 0;
    filesCheckForChanges();
    assert(files.current.entries[files.selected].directory);
    assert(!strcmp(files.current.entries[files.selected].name, "Link"));
    editorCloseFiles();
    assert(unlink(linkPath) == 0 && unlink(path) == 0);
    assert(rmdir(target) == 0 && rmdir(subdir) == 0 && rmdir(directory) == 0);
}
