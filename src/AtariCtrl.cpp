/* What a line hits: the polygons of the stage and of its objects, found through a grid. Walls, ground, shots and the
   camera use it. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cScrSetMdl.h"
#include "cScroll.h"
#include "caplib.h"
#include "libc.h"
#include "main.h"
#include "stdio.h"

#define SOURCE_FILE "D:/muhon/prog/AtariCtrl.cpp"

/* The index of a grid cell along one axis; rate = 1 / the size of a cell. */
#define blockAxis(rate, pos) ((u16)((pos) * (rate)))

cAtariData cAD;

cAtariData::cAtariData()
{
    checkNo = 0;
}

cAtariData::~cAtariData() {}

void cAtariData::cAtari_Init(u8 *data)
{
    setFileData(data);
    initBlock(file->blockNumX, file->blockNumZ);
    Set_BlockArray();
}

void cAtariData::cAtari_Release()
{
    for (u16 i = 0; i < blockNum; i++) {
        /* the first pass deletes the whole list, the others find NULL */
        for (u32 j = 0; j < block[i].num; j++) {
            if (block[i].obj) {
                Memory.set_heapKindCheckFlag(0);
                delete[] block[i].obj;
                block[i].obj = NULL;
            }
        }
    }
    if (block) {
        Memory.set_heapKindCheckFlag(0);
        delete[] block;
        block = NULL;
    }
}

void cAtariData::setFileData(u8 *data)
{
    fileData = data;
    if (data) {
        file = (ATARI_FILE *)data;
        fileBlock = (ATARI_FILE_BLOCK *)(data + sizeof(ATARI_FILE));
        u16 num = file->blockNum;
        if (num & 1) /* the polygons start at a multiple of 16 bytes */
            num++;
        filePoly = (cAtmPoly *)(data + (num * sizeof(ATARI_FILE_BLOCK) + sizeof(ATARI_FILE)));
        for (u32 i = 0; i < file->blockNum; i++)
            fileBlock[i].poly = (cAtmPoly *)((u32)fileBlock[i].poly + (u32)fileData);
    }
}

/* Whether the cell is already in the list. */
int cAtariData::CheckBlock(A_BLOCK_DATA &line, u16 no)
{
    for (u32 i = 0; i < line.num; i++) {
        if (line.no[i] == no)
            return 1;
    }
    return 0;
}

/* Seen from above: whether the line between two points crosses a side that is parallel to the x or the z axis. */
int cAtariData::CheckSenbun(f32 *from, f32 *to, f32 x0, f32 z0, f32 x1, f32 z1)
{
    f32 lineX = -1.0f; /* stays -1 if the side is not parallel to this axis */
    f32 lineZ = -1.0f;
    f32 minX = 0.0f;
    f32 maxX = 0.0f;
    f32 minZ = 0.0f;
    f32 maxZ = 0.0f;

    if (x0 == x1) {
        lineX = x0;
        if ((from[0] < lineX && to[0] < lineX) || (from[0] > lineX && to[0] > lineX))
            return 0;
        if (z0 < z1) {
            minZ = z0;
            maxZ = z1;
        } else {
            minZ = z1;
            maxZ = z0;
        }
        if ((from[2] < minZ && to[2] < minZ) || (from[2] > maxZ && to[2] > maxZ))
            return 0;
    } else if (z0 == z1) {
        lineZ = z0;
        if ((from[2] < lineZ && to[2] < lineZ) || (from[2] > lineZ && to[2] > lineZ))
            return 0;
        if (x0 < x1) {
            minX = x0;
            maxX = x1;
        } else {
            minX = x1;
            maxX = x0;
        }
        if ((from[0] < minX && to[0] < minX) || (from[0] > maxX && to[0] > maxX))
            return 0;
    }

    if (from[0] == to[0]) {
        f32 x = from[0];
        f32 low, high;
        if (from[2] < to[2]) {
            low = from[2];
            high = to[2];
        } else {
            low = to[2];
            high = from[2];
        }
        if (lineZ != -1.0f) {
            if (x < minX || x > maxX || low > lineZ || high < lineZ)
                return 0;
            return 1;
        }
        if (lineX != -1.0f) {
            if (x != lineX || low > maxZ || high < minZ)
                return 0;
            return 1;
        }
    } else if (from[2] == to[2]) {
        f32 low, high;
        if (from[0] < to[0]) {
            low = from[0];
            high = to[0];
        } else {
            low = to[0];
            high = from[0];
        }
        if (lineX != -1.0f) {
            if (from[2] < minZ || from[2] > maxZ || low > lineX || high < lineX)
                return 0;
            return 1;
        }
        if (lineZ != -1.0f) {
            if (from[2] != lineZ || low > maxX || high < minX)
                return 0;
            return 1;
        }
    }

    f32 slope = (to[2] - from[2]) / (to[0] - from[0]);
    f32 base = (to[0] * from[2] - from[0] * to[2]) / (to[0] - from[0]);
    if (lineX != -1.0f) {
        f32 z = slope * lineX + base;
        if (z < minZ || z > maxZ)
            return 0;
        return 1;
    }
    if (lineZ != -1.0f) {
        f32 x = (lineZ - base) / slope;
        if (x < minX || x > maxX)
            return 0;
        return 1;
    }
    return 0;
}

/* Collects the cells along a line, from one to the next through the side that the line crosses. Does not stop at
   ATARI_LINE_BLOCK_MAX: the callers check that only afterwards. */
void cAtariData::SearchBlockNo2(A_BLOCK_DATA &line, f32 *from, f32 *to)
{
    enum
    {
        SIDE_LEFT = 1,
        SIDE_BOTTOM = 2,
        SIDE_RIGHT = 4,
        SIDE_TOP = 8
    };
    f32 rate = 1.0f / BLOCK_SIZE;
    f32 size = BLOCK_SIZE;
    u16 numX = file->blockNumX;
    u16 blockZ = blockAxis(rate, from[2]);
    u16 endZ = blockAxis(rate, to[2]);
    u16 blockX = blockAxis(rate, from[0]);
    u16 endX = blockAxis(rate, to[0]);
    u16 no = blockX + blockZ * numX;
    u16 endNo = endX + endZ * numX;

    line.add(no);
    if (no == endNo)
        return;

    f32 dirX = to[0] - from[0];
    f32 dirZ = to[2] - from[2];
    f32 x = blockX * size;
    f32 z = blockZ * size;
    do {
        u8 side = 0; /* the sides of the cell that the line crosses */
        if (dirX < 0.0f) {
            if (CheckSenbun(from, to, x, z, x, z + size))
                side |= SIDE_LEFT;
        } else {
            if (CheckSenbun(from, to, x + size, z + size, x + size, z))
                side |= SIDE_RIGHT;
        }
        if (dirZ < 0.0f) {
            if (CheckSenbun(from, to, x + size, z, x, z))
                side |= SIDE_TOP;
        } else {
            if (CheckSenbun(from, to, x, z + size, x + size, z + size))
                side |= SIDE_BOTTOM;
        }

        if (side & SIDE_LEFT) {
            x -= size;
            no--;
        } else if (side & SIDE_RIGHT) {
            x += size;
            no++;
        }
        if (side & SIDE_BOTTOM) {
            z += size;
            no += numX;
        } else if (side & SIDE_TOP) {
            z -= size;
            no -= numX;
        }
        if (!side) {
            line.add(endNo);
            return;
        }
        line.add(no);
    } while (no != endNo);
}

/* Collects the cells along a line and the cells around them. */
void cAtariData::SearchBlockNo(A_BLOCK_DATA &line, f32 *from, f32 *to)
{
    u16 row[9];
    u32 rowNum;
    u32 i;
    f32 rate = 1.0f / BLOCK_SIZE;
    u16 numX = file->blockNumX;
    u16 blockZ = blockAxis(rate, from[2]);
    u16 blockX = blockAxis(rate, from[0]);
    u16 no = blockX + blockZ * numX;

    /* the cell of from and those around it */
    row[0] = no;
    if (blockZ == 0) {
        row[1] = no + numX;
        rowNum = 2;
    } else if (blockZ == file->blockNumZ - 1) {
        row[1] = no - numX;
        rowNum = 2;
    } else {
        row[1] = no - numX;
        row[2] = no + numX;
        rowNum = 3;
    }
    for (i = 0; i < rowNum; i++) {
        line.no[line.num++] = row[i];
        if (blockX == 0) {
            line.no[line.num++] = row[i] + 1;
        } else if (blockX == numX - 1) {
            line.no[line.num++] = row[i] - 1;
        } else {
            line.no[line.num++] = row[i] - 1;
            line.no[line.num++] = row[i] + 1;
        }
    }

    u16 endX, endZ;
    endZ = blockAxis(rate, to[2]);
    endX = blockAxis(rate, to[0]);
    u16 endNo = endX + endZ * numX;
    if (no == endNo)
        return;

    u16 oldNo = no;
    f32 dirX = to[0] - from[0];
    f32 dirZ = to[2] - from[2];
    f32 length = dirX * dirX + dirZ * dirZ;
    length = sqrtf(length);
    f32 stepX = dirX * 160.0f / length; /* a little less than a cell */
    f32 stepZ = dirZ * 160.0f / length;
    int end = 0;
    f32 count = 1.0f;
    f32 absDirX = dirX;
    f32 absStepX = stepX;
    if (absDirX < 0.0f)
        absDirX = -absDirX;
    if (absStepX < 0.0f)
        absStepX = -absStepX;
    do {
        u16 blockX, blockZ, no;
        /* A slip: looks only at x, so a line along z jumps straight to its last cell. */
        if (absStepX * count < absDirX) {
            blockZ = blockAxis(rate, stepZ * count + from[2]);
            blockX = blockAxis(rate, stepX * count + from[0]);
            no = blockX + blockZ * numX;
            count += 1.0f;
            if (oldNo == no)
                continue;
        } else {
            if (oldNo == endNo)
                return;
            blockX = endX;
            blockZ = endZ;
            no = endNo;
            end = 1;
        }
        row[0] = no;
        if (blockZ == 0) {
            row[1] = no + numX;
            rowNum = 2;
        } else if (blockZ == file->blockNumZ - 1) {
            row[1] = no - numX;
            rowNum = 2;
        } else {
            row[1] = no - numX;
            row[2] = no + numX;
            rowNum = 3;
        }
        for (i = 0; i < rowNum; i++) {
            if (!CheckBlock(line, row[i]))
                line.no[line.num++] = row[i];
            if (blockX == 0) {
                if (!CheckBlock(line, row[i] + 1))
                    line.no[line.num++] = row[i] + 1;
            } else if (blockX == numX - 1) {
                if (!CheckBlock(line, row[i] - 1))
                    line.no[line.num++] = row[i] - 1;
            } else {
                if (!CheckBlock(line, row[i] - 1))
                    line.no[line.num++] = row[i] - 1;
                if (!CheckBlock(line, row[i] + 1))
                    line.no[line.num++] = row[i] + 1;
            }
        }
        oldNo = no;
    } while (!end);
}

/* Finds the point where a line passes through a polygon, only from its front. */
int cAtariData::HitCheckPolygon(VEC &out, f32 *from, f32 *to, f32 *p0, f32 *p1, f32 *p2, f32 *p3, f32 *normal)
{
    VEC cross[4];
    VEC way[4];
    VEC side[4];
    VEC dir;

    capVu0SubVectorXYZ(way[0], from, p0);
    capVu0SubVectorXYZ(way[1], to, p0);
    f32 fromDist = sceVu0InnerProduct(way[0], normal);
    f32 toDist = sceVu0InnerProduct(way[1], normal);
    if (fromDist * toDist > 0.0f)
        return 0;
    if (toDist == 0.0f && fromDist == 0.0f)
        return 0;

    capVu0SubVectorXYZ(side[0], p1, p0);
    capVu0SubVectorXYZ(side[1], p2, p1);
    capVu0SubVectorXYZ(side[2], p3, p2);
    capVu0SubVectorXYZ(side[3], p0, p3);
    capVu0SubVectorXYZ(dir, to, from);
    sceVu0OuterProduct(cross[0], side[0], dir);
    sceVu0OuterProduct(cross[1], side[1], dir);
    sceVu0OuterProduct(cross[2], side[2], dir);
    sceVu0OuterProduct(cross[3], side[3], dir);
    capVu0SubVectorXYZ(way[1], from, p1);
    capVu0SubVectorXYZ(way[2], from, p2);
    capVu0SubVectorXYZ(way[3], from, p3);
    if (sceVu0InnerProduct(cross[0], way[0]) >= 0.0f && sceVu0InnerProduct(cross[1], way[1]) >= 0.0f
        && sceVu0InnerProduct(cross[2], way[2]) >= 0.0f && sceVu0InnerProduct(cross[3], way[3]) >= 0.0f) {
        f32 rate = sceVu0InnerProduct(dir, normal);
        if (fromDist == 0.0f || rate == 0.0f)
            rate = 0.0f;
        else
            rate = -fromDist / rate;
        if (rate > 1.0f || rate < 0.0f)
            return 0;
        capVu0ScaleVector(out, dir, rate);
        capVu0AddVectorXYZ(out, out, from);
        return 1;
    }
    return 0;
}

void cAtariData::HitCheckBlock(f32 *from, f32 *to, u32 kind, u16 no)
{
    VEC pos;
    u32 num = fileBlock[no].num;
    cAtmPoly *poly = fileBlock[no].poly;

    g_poly_num += num;
    for (u32 i = 0; i < num; i++) {
        if (poly[i].flag & kind) {
            if (HitCheckPolygon(pos, from, to, poly[i].pos[0], poly[i].pos[1], poly[i].pos[2], poly[i].pos[3],
                                poly[i].normal)) {
                copyVec(hitPos[hitNum], pos);
                copyVec(hitPoly[hitNum].normal, poly[i].normal);
                hitPoly[hitNum].flag = poly[i].flag;
                hitNum++;
            }
        }
    }
}

/* The polygon that was hit the last time is tested first; if it is hit again, the others are skipped. */
void cAtariData::HitCheckBlockSavePolyDataPointer(f32 *from, f32 *to, u32 kind, u16 no, cAtmPoly **last)
{
    VEC pos;
    cAtmPoly *poly;

    if (*last) {
        poly = *last;
        if (HitCheckPolygon(pos, from, to, poly->pos[0], poly->pos[1], poly->pos[2], poly->pos[3], poly->normal)) {
            copyVec(hitPos[hitNum], pos);
            copyVec(hitPoly[hitNum].normal, poly->normal);
            hitPoly[hitNum].flag = poly->flag;
            hitPoly[hitNum].poly = poly;
            hitNum++;
            return;
        }
    }
    u32 num = fileBlock[no].num;
    poly = fileBlock[no].poly;
    g_poly_num += num;
    for (u32 i = 0; i < num; i++) {
        if (poly[i].flag & kind) {
            if (HitCheckPolygon(pos, from, to, poly[i].pos[0], poly[i].pos[1], poly[i].pos[2], poly[i].pos[3],
                                poly[i].normal)) {
                copyVec(hitPos[hitNum], pos);
                copyVec(hitPoly[hitNum].normal, poly[i].normal);
                hitPoly[hitNum].flag = poly[i].flag;
                hitPoly[hitNum].poly = &poly[i];
                hitNum++;
            }
        }
    }
}

/* Rotates the vertices and the normal of a polygon, and moves the vertices. */
void cAtariData::RotateObj(MTX corner, f32 *normal, f32 *pos, f32 *ang)
{
    MTX rot;
    VEC work;

    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixX(rot, rot, ang[0]);
    sceVu0RotMatrixY(rot, rot, ang[1]);
    sceVu0RotMatrixZ(rot, rot, ang[2]);
    for (u32 i = 0; i < 4; i++) {
        capVu0ApplyMatrixXYZ(work, rot, corner[i]);
        capVu0AddVectorXYZ(corner[i], pos, work);
    }
    capVu0ApplyMatrixXYZ(normal, rot, normal);
    normal[3] = 1.0f;
}

/* Tests the polygons of one object. Returns whether one of the kind objKind was hit; only hits on the kind `kind` are recorded. */
int cAtariData::HitCheckBlock_Poly(f32 *from, f32 *to, u32 kind, u8 *data, f32 *pos, f32 *ang, u32 objKind)
{
    VEC corner[4];
    VEC out;
    VEC line[2];
    MTX rot;
    VEC normal;
    u32 i, j;

    objData = (ATARI_OBJ *)data;
    cAtmPoly *poly = objData->poly;
    f32 radius = objData->radius;
    if ((from[0] < pos[0] - radius && to[0] < pos[0] - radius)
        || (from[0] > pos[0] + radius && to[0] > pos[0] + radius))
        return 0;
    if ((from[2] < pos[2] - radius && to[2] < pos[2] - radius)
        || (from[2] > pos[2] + radius && to[2] > pos[2] + radius))
        return 0;

    capVu0SubVectorXYZ(line[0], from, pos);
    capVu0SubVectorXYZ(line[1], to, pos);
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixX(rot, rot, ang[0]);
    sceVu0RotMatrixY(rot, rot, ang[1]);
    sceVu0RotMatrixZ(rot, rot, ang[2]);
    for (i = 0; i < 2; i++)
        line[i][3] = 1.0f;

    u32 num = objData->polyNum;
    int hit = 0;
    for (i = 0; i < num; i++) {
        if ((poly[i].flag & kind) || (poly[i].flag & objKind)) {
            for (j = 0; j < 4; j++)
                capVu0ApplyMatrixXYZ(corner[j], rot, poly[i].pos[j]);
            capVu0ApplyMatrixXYZ(normal, rot, poly[i].normal);
            if (HitCheckPolygon(out, line[0], line[1], corner[0], corner[1], corner[2], corner[3], normal)) {
                if (!hit) {
                    u32 objFlag = poly[i].flag & objKind;
                    hit = objFlag != 0;
                }
                if (poly[i].flag & kind) {
                    capVu0AddVectorXYZ(out, pos, out);
                    hitPos[hitNum] = out;
                    copyVec(hitPoly[hitNum].normal, normal);
                    hitPoly[hitNum].flag = poly[i].flag;
                    hitNum++;
                }
            }
        }
    }
    return hit;
}

void cAtariData::HitCheckBlock_Obj2(f32 *from, f32 *to, u32 kind, u16 no, u32 objKind, int *objNum, cObj **obj)
{
    g_haiti_num += block[no].num;
    for (int i = 0; i < block[no].num; i++) {
        cScrSetMdl *mdl = block[no].obj[i];
        if (mdl->atariData && !mdl->forcedHide && mdl->atariCheckNo != checkNo) {
            if (HitCheckBlock_Poly(from, to, kind, mdl->atariData, mdl->pos, mdl->ang, objKind) && obj) {
                int found = 0;
                for (int j = 0; j < *objNum; j++) {
                    if (obj[j] == block[no].obj[i]) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    obj[*objNum] = block[no].obj[i];
                    (*objNum)++;
                }
            }
            block[no].obj[i]->atariCheckNo = checkNo;
        }
    }
}

/* As HitCheckBlock_Obj2(); last is not used for objects. */
void cAtariData::HitCheckBlock_Obj2SavePolyPointer(f32 *from, f32 *to, u32 kind, u16 no, u32 objKind, int *objNum,
                                                   cObj **obj, cAtmPoly **last)
{
    g_haiti_num += block[no].num;
    for (int i = 0; i < block[no].num; i++) {
        cScrSetMdl *mdl = block[no].obj[i];
        if (mdl->atariData && !mdl->forcedHide && mdl->atariCheckNo != checkNo) {
            if (HitCheckBlock_Poly(from, to, kind, mdl->atariData, mdl->pos, mdl->ang, objKind) && obj) {
                int found = 0;
                for (int j = 0; j < *objNum; j++) {
                    if (obj[j] == block[no].obj[i]) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    obj[*objNum] = block[no].obj[i];
                    (*objNum)++;
                }
            }
            block[no].obj[i]->atariCheckNo = checkNo;
        }
    }
}

/* Returns the index of the value that divides the list for the sort, -1 if all values are equal. */
int cAtariData::SortDivide(f32 *dist, u16 first, u16 last)
{
    u16 i = first + 1;
    while (i <= last && dist[first] == dist[i])
        i++;
    if (i > last)
        return -1;
    if (dist[first] >= dist[i])
        return first;
    return i;
}

u16 cAtariData::SortSub(MTX pos, cHitPoly *poly, f32 *dist, u16 first, u16 last, f32 middle)
{
    u16 left = first;
    u16 right = last;
    while (left <= right) {
        while (left <= last && dist[left] < middle)
            left++;
        while (right >= first && dist[right] >= middle)
            right--;
        if (left > right)
            break;

        f32 tmpPos[4];
        tmpPos = pos[left];
        pos[left] = pos[right];
        pos[right] = tmpPos;
        cHitPoly tmpPoly = poly[left];
        poly[left] = poly[right];
        poly[right] = tmpPoly;
        f32 tmpDist = dist[left];
        dist[left] = dist[right];
        dist[right] = tmpDist;
        left++;
        right--;
    }
    return left;
}

void cAtariData::QuickSort(MTX pos, cHitPoly *poly, f32 *dist, u16 first, u16 last)
{
    if (first == last)
        return;
    int no = SortDivide(dist, first, last);
    if (no != -1) {
        u16 middle = SortSub(pos, poly, dist, first, last, dist[no]);
        QuickSort(pos, poly, dist, first, middle - 1);
        QuickSort(pos, poly, dist, middle, last);
    }
}

/* Sorts the hits, the nearest first, by the distance along the first axis on which their positions differ. */
void cAtariData::SortData(f32 *from)
{
    f32 dist[ATARI_HIT_MAX];
    u16 i, j;

    if (hitNum < 2)
        return;
    for (u16 axis = 0; axis < 3; axis++) {
        for (i = 1; i < hitNum; i++) {
            f32 diff = hitPos[0][axis] - hitPos[i][axis];
            if (!(ABS(diff) <= 0.005f))
                break;
        }
        if (i < hitNum) {
            for (j = 0; j < hitNum; j++) {
                dist[j] = hitPos[j][axis] - from[axis];
                dist[j] = ABS(dist[j]);
            }
            break;
        }
    }
    QuickSort(hitPos, hitPoly, dist, 0, hitNum - 1);
}

/* Finds what a line hits: the polygons of the stage, and those of the objects in the same cells. */
u32 *cAtariData::HitCheck(u32 &num, f32 *from, f32 *to, u32 kind, u32 kind2, u32 objKind, int *objNum, cObj **obj)
{
    A_BLOCK_DATA line;

    hit_check_num++;
    if (from[3] != 1.0f || to[3] != 1.0f) {
        from[3] = 1.0f;
        to[3] = 1.0f;
    }
    if (from[0] == to[0] && from[1] == to[1] && from[2] == to[2]) {
        num = 0;
        return NULL;
    }
    if (!kind && !kind2 && !objKind) {
        num = 0;
        return NULL;
    }
    checkNo++;
    if (!fileData) {
        num = 0;
        return NULL;
    }
    line.num = 0;
    hitNum = 0;
    if (objKind && !objNum)
        hitObjNum = 0;
    SearchBlockNo2(line, from, to);
    if (line.num >= ATARI_LINE_BLOCK_MAX) {
        num = 0;
        return NULL;
    }
    for (u32 i = 0; i < line.num; i++) {
        if (line.no[i] >= file->blockNum)
            continue;
        HitCheckBlock(from, to, kind, line.no[i]);
        if (!objNum)
            HitCheckBlock_Obj2(from, to, kind, line.no[i], objKind, &hitObjNum, hitObj);
        else
            HitCheckBlock_Obj2(from, to, kind, line.no[i], objKind, objNum, obj);
    }
    num = hitNum;
    if (num == 0)
        return NULL;
    SortData(from);
    return (u32 *)this;
}

/* As HitCheck(), but keeps the polygon that was hit for the next call. A slip: cHitPoly::poly is not set for a
   polygon of an object, so an older one is kept. */
u32 *cAtariData::HitCheckPointerSave(u32 &num, f32 *from, f32 *to, u32 kind, u32 kind2, cAtmPoly **last, u32 objKind,
                                     int *objNum, cObj **obj)
{
    A_BLOCK_DATA line;

    hit_check_num++;
    if (from[3] != 1.0f || to[3] != 1.0f) {
        from[3] = 1.0f;
        to[3] = 1.0f;
    }
    if (from[0] == to[0] && from[1] == to[1] && from[2] == to[2]) {
        num = 0;
        return NULL;
    }
    if (!kind && !kind2 && !objKind) {
        scePrintf("ERROR : NO FLAG\n");
        num = 0;
        return NULL;
    }
    checkNo++;
    if (!fileData) {
        num = 0;
        return NULL;
    }
    line.num = 0;
    hitNum = 0;
    if (objKind && !objNum)
        hitObjNum = 0;
    SearchBlockNo2(line, from, to);
    if (line.num >= ATARI_LINE_BLOCK_MAX) {
        num = 0;
        return NULL;
    }
    for (u32 i = 0; i < line.num; i++) {
        if (line.no[i] >= file->blockNum) {
            num = 0;
            return NULL;
        }
        HitCheckBlockSavePolyDataPointer(from, to, kind, line.no[i], last);
        if (!objNum)
            HitCheckBlock_Obj2(from, to, kind, line.no[i], objKind, &hitObjNum, hitObj);
        else
            HitCheckBlock_Obj2(from, to, kind, line.no[i], objKind, objNum, obj);
    }
    num = hitNum;
    if (num == 0)
        return NULL;
    SortData(from);
    *last = hitPoly[0].poly;
    return (u32 *)this;
}

/* Whether the line hits a polygon of the object. The line is transformed into the space of the object. */
int cAtariData::HitCheckBlock_Poly_One(f32 *from, f32 *to, u32 kind, u8 *data, f32 *pos, f32 *ang)
{
    VEC out;
    VEC line[2];
    MTX rot;
    MTX inverse;
    u32 i;

    objData = (ATARI_OBJ *)data;
    cAtmPoly *poly = objData->poly;
    f32 radius = objData->radius;
    if ((from[0] < pos[0] - radius && to[0] < pos[0] - radius)
        || (from[0] > pos[0] + radius && to[0] > pos[0] + radius))
        return 0;
    if ((from[2] < pos[2] - radius && to[2] < pos[2] - radius)
        || (from[2] > pos[2] + radius && to[2] > pos[2] + radius))
        return 0;

    capVu0SubVectorXYZ(line[0], from, pos);
    capVu0SubVectorXYZ(line[1], to, pos);
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixX(rot, rot, ang[0]);
    sceVu0RotMatrixY(rot, rot, ang[1]);
    sceVu0RotMatrixZ(rot, rot, ang[2]);
    sceVu0InversMatrix(inverse, rot);
    for (i = 0; i < 2; i++) {
        capVu0ApplyMatrixXYZ(line[i], inverse, line[i]);
        line[i][3] = 1.0f;
    }

    u32 num = objData->polyNum;
    for (i = 0; i < num; i++) {
        if (poly[i].flag & kind) {
            if (HitCheckPolygon(out, line[0], line[1], poly[i].pos[0], poly[i].pos[1], poly[i].pos[2], poly[i].pos[3],
                                poly[i].normal))
                return 1;
        }
    }
    return 0;
}

int cAtariData::HitCheckBlock_Obj2_One(f32 *from, f32 *to, u32 kind, u16 no)
{
    for (int i = 0; i < block[no].num; i++) {
        cScrSetMdl *mdl = block[no].obj[i];
        if (mdl->atariData && !mdl->forcedHide && mdl->atariCheckNo != checkNo) {
            if (HitCheckBlock_Poly_One(from, to, kind, mdl->atariData, mdl->pos, mdl->ang))
                return 1;
            block[no].obj[i]->atariCheckNo = checkNo;
        }
    }
    return 0;
}

/* As HitCheckBlock_Obj2_One(); last is not used. */
int cAtariData::HitCheckBlock_Obj2_OneSavePolyDataPointer(f32 *from, f32 *to, u32 kind, u16 no, cAtmPoly **last)
{
    for (int i = 0; i < block[no].num; i++) {
        cScrSetMdl *mdl = block[no].obj[i];
        if (mdl->atariData && !mdl->forcedHide && mdl->atariCheckNo != checkNo) {
            if (HitCheckBlock_Poly_One(from, to, kind, mdl->atariData, mdl->pos, mdl->ang))
                return 1;
            block[no].obj[i]->atariCheckNo = checkNo;
        }
    }
    return 0;
}

int cAtariData::HitCheckBlock_One(f32 *from, f32 *to, u32 kind, u16 no)
{
    VEC pos;
    u32 num = fileBlock[no].num;
    cAtmPoly *poly = fileBlock[no].poly;

    for (u32 i = 0; i < num; i++) {
        if (poly[i].flag & kind) {
            if (HitCheckPolygon(pos, from, to, poly[i].pos[0], poly[i].pos[1], poly[i].pos[2], poly[i].pos[3],
                                poly[i].normal))
                return 1;
        }
    }
    return 0;
}

int cAtariData::HitCheckBlock_OneSavePolyPointer(f32 *from, f32 *to, u32 kind, u16 no, cAtmPoly **last)
{
    VEC pos;
    cAtmPoly *poly;

    if (*last) {
        poly = *last;
        if (poly->flag & kind) {
            if (HitCheckPolygon(pos, from, to, poly->pos[0], poly->pos[1], poly->pos[2], poly->pos[3], poly->normal))
                return 1;
        }
    }
    u32 num = fileBlock[no].num;
    poly = fileBlock[no].poly;
    for (u32 i = 0; i < num; i++) {
        if (poly[i].flag & kind) {
            if (HitCheckPolygon(pos, from, to, poly[i].pos[0], poly[i].pos[1], poly[i].pos[2], poly[i].pos[3],
                                poly[i].normal)) {
                *last = &poly[i];
                return 1;
            }
        }
    }
    *last = NULL;
    return 0;
}

int cAtariData::HitCheck(f32 *from, f32 *to, u32 kind, u32 kind2)
{
    A_BLOCK_DATA line;

    checkNo++;
    hit_check_num++;
    if (!fileData)
        return 0;
    if (from[3] != 1.0f || to[3] != 1.0f) {
        from[3] = 1.0f;
        to[3] = 1.0f;
    }
    if (from[0] == to[0] && from[1] == to[1] && from[2] == to[2])
        return 0;
    if (!kind && !kind2)
        return 0;
    hitNum = 0;
    line.num = 0;
    SearchBlockNo2(line, from, to);
    if (line.num >= ATARI_LINE_BLOCK_MAX)
        return 0;
    for (u32 i = 0; i < line.num; i++) {
        if (line.no[i] >= file->blockNum)
            return 0;
        if (HitCheckBlock_One(from, to, kind, line.no[i]))
            return 1;
        if (HitCheckBlock_Obj2_One(from, to, kind, line.no[i]))
            return 1;
    }
    return 0;
}

int cAtariData::HitCheckPointerSaveBool(f32 *from, f32 *to, u32 kind, u32 kind2, cAtmPoly **last)
{
    A_BLOCK_DATA line;

    checkNo++;
    hit_check_num++;
    if (!fileData)
        return 0;
    hitNum = 0;
    line.num = 0;
    SearchBlockNo2(line, from, to);
    for (u32 i = 0; i < line.num; i++) {
        if (line.no[i] >= file->blockNum)
            return 0;
        if (HitCheckBlock_OneSavePolyPointer(from, to, kind, line.no[i], last))
            return 1;
        if (HitCheckBlock_Obj2_One(from, to, kind, line.no[i]))
            return 1;
    }
    return 0;
}

/* These read the result of HitCheck: the position, the normal and the flags of a hit. They return 0 if it exists. */
int cAtariData::getKoten(u32 *result, u32 no, f32 *out)
{
    cAtariData *data = (cAtariData *)result;
    if (no >= data->hitNum)
        return 1;
    copyVec(out, data->hitPos[no]);
    return 0;
}

int cAtariData::getHosen(u32 *result, u32 no, f32 *out)
{
    cAtariData *data = (cAtariData *)result;
    if (no >= data->hitNum)
        return 1;
    copyVec(out, data->hitPoly[no].normal);
    return 0;
}

int cAtariData::getFlag(u32 *result, u32 no, u32 &out)
{
    cAtariData *data = (cAtariData *)result;
    if (no >= data->hitNum)
        return 1;
    out = data->hitPoly[no].flag;
    return 0;
}

f32 cAtariData::getHankei(void *data)
{
    return ((ATARI_OBJ *)data)->radius;
}

/* Whether a circle around a point in the cell "from" reaches into the cell "no", one of its eight neighbours. */
int cAtariData::Get_BlockPoint(u16 from, u16 no, f32 *pos, f32 radius)
{
    VEC point = { 0.0f, 0.0f, 0.0f, 1.0f };
    int diff = no - from;

    if (diff == -blockNumX - 1) {
        point[0] = (from % blockNumX) * blockSize;
        point[2] = (from / blockNumX) * blockSize;
    } else if (diff == -blockNumX) {
        point[0] = pos[0];
        point[2] = (from / blockNumX) * blockSize;
    } else if (diff == -blockNumX + 1) {
        point[0] = (from % blockNumX + 1) * blockSize;
        point[2] = (from / blockNumX) * blockSize;
    } else if (diff == -1) {
        point[0] = (from % blockNumX) * blockSize;
        point[2] = pos[2];
    } else if (diff == 0) {
    } else if (diff == 1) {
        point[0] = (from % blockNumX + 1) * blockSize;
        point[2] = pos[2];
    } else if (diff == blockNumX - 1) {
        point[0] = (from % blockNumX) * blockSize;
        point[2] = (from / blockNumX + 1) * blockSize;
    } else if (diff == blockNumX) {
        point[0] = pos[0];
        point[2] = (from / blockNumX + 1) * blockSize;
    } else if (diff == blockNumX + 1) {
        point[0] = (from % blockNumX + 1) * blockSize;
        point[2] = (from / blockNumX + 1) * blockSize;
    }
    point[1] = pos[1];
    if (capVu0LengthAB(pos, point) <= radius)
        return 1;
    return 0;
}

/* Stores the objects that reach into a cell, from the cells around it. */
void cAtariData::Check_BlockAndBlock(A_BLOCK_DATA &around, u16 no)
{
    cScrSetMdl *found[28]; /* the number of objects is not checked */
    int num = 0;

    for (u32 i = 0; i < around.num; i++) {
        int z = around.no[i] / file->blockNumX;
        int x = around.no[i] % file->blockNumX;
        cScrSetMdl *mdl = pScrSetWork->block.first[z * BLOCK_LINE_NUM + x];
        while (mdl) {
            if (mdl->atariData) {
                if (no == around.no[i])
                    found[num++] = mdl;
                else if (Get_BlockPoint(no, around.no[i], mdl->pos, ((ATARI_OBJ *)mdl->atariData)->radius))
                    found[num++] = mdl;
            }
            mdl = mdl->next;
        }
    }
    if (num == 0) {
        block[no].num = 0;
        block[no].obj = NULL;
    } else {
        block[no].num = num;
        block[no].obj = new (blockHeap, 1, SOURCE_FILE, 2589) cScrSetMdl *[num];
        for (int i = 0; i < block[no].num; i++)
            block[no].obj[i] = found[i];
    }
}

void cAtariData::Set_BlockArray()
{
    A_BLOCK_DATA around;
    VEC from = { 0.0f, 0.0f, 0.0f, 1.0f };
    VEC to = { 0.0f, 0.0f, 0.0f, 1.0f };

    for (u16 i = 0; i < blockNum; i++) {
        from[0] = (i % blockNumX) * blockSize + blockSize * 0.5f;
        from[2] = (u16)(i / blockNumX) * blockSize + blockSize * 0.5f;
        copyVec(to, from);
        around.num = 0;
        SearchBlockNo(around, from, to);
        Check_BlockAndBlock(around, i);
    }
}
