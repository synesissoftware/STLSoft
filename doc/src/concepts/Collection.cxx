/*
 * Created: 15th November 2026
 * Updated: 15th November 2026
 */


/** \defgroup group__concept__collection Collection Concept
 * \ingroup group__concepts
 *
 * \brief A range of elements delimited by begin() and end().
 *
 * A Container (\ref group__concept__container) is a Collection that owns
 *   its elements.
 *
 * - \c begin() and \c end() delimit the half-open range of elements;
 * - Advancing an iterator obtained from \c begin() reaches \c end();
 * - The element type is the iterator's \c value_type. When the collection
 *   also defines \c value_type, that is the same type;
 * - The collection need not own its elements. A view, a sequence, or a
 *   veneer over another object is a Collection;
 * - Deriving \c stlsoft::stl_collection_tag declares that the type provides
 *   \c begin() and \c end();
 * - \c size(), \c cbegin(), and \c cend() are not required.
 *
 * \sa stlsoft::stl_collection_tag
 */
