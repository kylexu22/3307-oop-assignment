#ifndef PAGE_H
#define PAGE_H

/**
 * @brief Interface for all page classes in the UI
 * All specific page implementations must inherit from this interface
 */
class Page {
public:
    virtual ~Page() = default;
    
    /**
     * @brief Display the page content
     */
    virtual void display() = 0;
    
    /**
     * @brief Refresh the page content
     */
    virtual void refresh() = 0;
};

#endif // PAGE_H

