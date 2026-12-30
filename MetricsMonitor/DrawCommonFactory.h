#pragma once
#include "stdafx.h"
#include <memory>
#include "IDrawCommon.h"
#include "DrawCommon.h"
#include "TaskBarDlgDrawCommon.h"
#include "DrawCommonHelper.h"

template <class T>
struct StackObjectDeleter
{
    using pointer = std::add_pointer_t<T>;
    void operator()(pointer p_stack_object) const noexcept
    {
        if (p_stack_object)
        {
            Destroy(p_stack_object);
        }
    }
};
using UniqueIDrawCommon = std::unique_ptr<void, StackObjectDeleter<IDrawCommon>>;
using UniqueIDrawBuffer = std::unique_ptr<void, StackObjectDeleter<IDrawBuffer>>;

/**
 * @brief After adding a new renderer type, add it to the template arguments of the type below.
 *
 */
using DrawCommonUnionStorage = AlignedUnionStorage<CDrawCommon, CTaskBarDlgDrawCommon>;
/**
 * @brief After adding a new buffer type (which submits drawn window content to the system on destruction), add it to the template arguments of the type below.
 *
 */
using DrawBufferUnionStorage = AlignedUnionStorage<CDrawDoubleBuffer, CTaskBarDlgDrawBuffer, CTaskBarDlgDrawBufferUseDComposition>;
struct InvolvedDrawCommonStorages
{
    DrawBufferUnionStorage m_draw_buffer_union_storage{};
    DrawCommonUnionStorage m_draw_common_union_storage{};
};
/**
 * @brief Stack memory block holding DrawCommon and DrawBuffer storage along with their unique pointers,
 Note: Destroys DrawCommon before DrawBuffer
 *
 */
struct AllInvolvedDrawCommonObjectsStorage
{
    InvolvedDrawCommonStorages m_storage{};
    // Destroy DrawCommon before destroying DrawBuffer
    UniqueIDrawBuffer m_unique_draw_buffer{};
    UniqueIDrawCommon m_unique_draw_common{};

    AllInvolvedDrawCommonObjectsStorage() = default;
    ~AllInvolvedDrawCommonObjectsStorage() = default;
    // Disable copy and move
    AllInvolvedDrawCommonObjectsStorage(const AllInvolvedDrawCommonObjectsStorage&) = delete;
    AllInvolvedDrawCommonObjectsStorage& operator=(const AllInvolvedDrawCommonObjectsStorage&) = delete;
};
using AllInvolvedDrawCommonObjectsInitializer = std::function<void(IDrawBuffer*, IDrawCommon*)>;
using TaggedAllInvolvedDrawCommonObjectsInitializer =
    std::pair<DrawCommonHelper::RenderType, AllInvolvedDrawCommonObjectsInitializer>;

/**
 * @brief Initializes the renderer and buffer in stack memory using the function for the given RenderType.
 *
 * @param ref_object_storage Stack memory object containing the pointer with exclusive ownership of that memory
 * @param render_type Renderer type enum
 * @param initializer_list Collection of renderer type enums and their initializer functions
 * @return std::tuple<IDrawBuffer*, IDrawCommon*> Non-owning raw pointers
 */
auto GetInterfaceFromAllInvolvedDrawCommonObjects(
    AllInvolvedDrawCommonObjectsStorage& ref_object_storage,
    DrawCommonHelper::RenderType render_type,
    std::initializer_list<TaggedAllInvolvedDrawCommonObjectsInitializer> initializer_list)
    -> std::tuple<IDrawBuffer*, IDrawCommon*>;
